/**
 * \file DataWidgetWrapper.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - the includes should be defined in the header file
 *   - atomic variables should use snake_case
 *   - instances of classes should use camelCase
 *   - method names are camelCase
 *   - always use braces
 *   - braces start in new line
 *   - indent with four tabs
 */
#include "DataWidgetWrapper.hpp"

#include <mars_ode_physics/objects/Frame.hpp>

#include <iostream>
#include <QPushButton>

namespace mars
{
    namespace entity_view
    {
        namespace constants
        {
            const char* kLocalCoordinateGroupName{"local coordinate"};
            const char* kGlobalCoordinateGroupName{"global coordinate"};
            const char* kLocalPositionName{"translation"};
            const char* kGlobalPositionName{"position"};
        } // end namespace constants

        DataWidgetWrapper::DataWidgetWrapper(QWidget* parent, mars::interfaces::ControlCenter* const controlCenter) :
            QWidget(parent),
            envireGraph_(mars::interfaces::ControlCenter::envireGraph),
            controlCenter_(controlCenter),
            dataWidget_(new mars::config_map_gui::DataWidget{this, nullptr, true}),
            currentNodeType_(boost::none),
            currentNodeName_(boost::none)
        {
            QPushButton* refreshValuesButton = new QPushButton(this);
            refreshValuesButton->setText("Refresh values");
            QObject::connect(refreshValuesButton, SIGNAL(released()), this, SLOT(slotRefreshValues()));

            QObject::connect(dataWidget_, SIGNAL(valueChanged(std::string, std::string)), this, SLOT(slotValueChanged(std::string, std::string)));
            dataWidget_->setDisabled(true);
            QVBoxLayout* layout = new QVBoxLayout{this};
            layout->addWidget(refreshValuesButton);
            layout->addWidget(dataWidget_);
            setLayout(layout);
        }

        // @getAbsolutePose: This is essentially copy paste of mars::envire_mars_graphics::EnvireMarsGraphics::itemAdded
        mars::interfaces::AbsolutePose* DataWidgetWrapper::getAbsolutePose(const envire::core::FrameId& frameId)
        {
            if (!envireGraph_->containsItems<envire::core::Item<interfaces::AbsolutePose>>(frameId))
            {
                return nullptr;
            }
            
            // This returns THE FIRST AbsolutePoseItem and throws if there is none. 
            envire::core::EnvireGraph::ItemIterator<envire::core::Item<interfaces::AbsolutePose>> it = 
                envireGraph_->getItem<envire::core::Item<interfaces::AbsolutePose>>(frameId);
            return &it->getData();
        }

        envire::core::FrameId DataWidgetWrapper::getFrameId(std::shared_ptr<mars::interfaces::DynamicObject> dynamicObject) const
        {
            envire::core::FrameId resultFrameId;
            const auto& envireRoot = envireGraph_->vertex("world");
            envireGraph_->breadthFirstSearch(envireRoot, boost::visitor(FrameLocator(dynamicObject, resultFrameId)));
            return resultFrameId;
        }

        envire::core::FrameId DataWidgetWrapper::getParentFrameId(const envire::core::FrameId& frameId) const
        {
            envire::core::FrameId resultFrameId;
            const auto& envireRoot = envireGraph_->vertex("world");
            envireGraph_->breadthFirstSearch(envireRoot, boost::visitor(ParentFrameLocator(frameId, resultFrameId)));
            return resultFrameId;
        }

        // @getSubControlCenter: This is essentially copy paste of envire_mars_ode_physics::EnvireOdePhysicsPlugins::getControlCenter
        std::shared_ptr<mars::interfaces::SubControlCenter> DataWidgetWrapper::getSubControlCenter(const envire::core::FrameId& frameId)
        {
            const auto& graphTreeView = mars::interfaces::ControlCenter::graphTreeView;

            // search for physics interface in graph
            bool done = false;
            envire::core::FrameId currentFrameId = frameId;
            while(!done)
            {
                const auto& vertex = envireGraph_->vertex(currentFrameId);
                auto& parentVertex = graphTreeView->tree[vertex].parent;
                // todo: check if this check is correct
                if(parentVertex)
                {
                    currentFrameId = envireGraph_->getFrameId(parentVertex);
                    try
                    {
                        using SubControlItem = envire::core::Item<std::shared_ptr<mars::interfaces::SubControlCenter>>;
                        envire::core::EnvireGraph::ItemIterator<SubControlItem> it = envireGraph_->getItem<SubControlItem>(currentFrameId);
                        return it->getData();
                    }
                    catch (...)
                    {
                    }
                }
                else
                {
                    done = true;
                }
            }
            return nullptr;
        }

        void DataWidgetWrapper::setupDataWidgetForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId)
        {
            // root frame
            if (childFrameId == parentFrameId)
            {
                return;
            }

            dataWidget_->setEnabled(true);
            dataWidget_->setEditPattern(std::vector<std::string>{
                "../" + *currentNodeName_ + "/" + constants::kGlobalCoordinateGroupName + "/*",
                "../" + *currentNodeName_ + "/" + constants::kLocalCoordinateGroupName + "/*"
            });

            configmaps::ConfigMap map = setupConfigMapForFrame(childFrameId, parentFrameId);
            dataWidget_->setConfigMap(*currentNodeName_, map);
        }

        configmaps::ConfigMap DataWidgetWrapper::setupConfigMapForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId)
        {
            configmaps::ConfigMap map;
            //  frameIds
            map["frameID"] = static_cast<std::string>(childFrameId);
            map["parent frameID"] = static_cast<std::string>(parentFrameId);
            //  global coordinates
            configmaps::ConfigItem globalCoordinateConfigItem;
            const mars::interfaces::AbsolutePose* absolutePose = getAbsolutePose(childFrameId);
            globalCoordinateConfigItem[constants::kGlobalPositionName] = ConfigItemHelper::setupFromMarsVector(absolutePose->position); // TODO Change to global
            globalCoordinateConfigItem["rotation"] = ConfigItemHelper::setupFromMarsQuaternion(absolutePose->rotation, true); // TODO Change to global
            map[constants::kGlobalCoordinateGroupName] = globalCoordinateConfigItem;
            //  local coordinates
            configmaps::ConfigItem localCoordinateConfigItem;
            const envire::core::Transform& transformation = envireGraph_->getTransform(parentFrameId, childFrameId);
            localCoordinateConfigItem[constants::kLocalPositionName] = ConfigItemHelper::setupFromBaseVector3d(transformation.transform.translation); 
            localCoordinateConfigItem["rotation"] = ConfigItemHelper::setupFromBaseQuaterniond(transformation.transform.orientation, true);
            map[constants::kLocalCoordinateGroupName] = localCoordinateConfigItem;

            return map;
        }

        void DataWidgetWrapper::modifyForFrame(const std::string& name, const std::string& value)
        {
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};

            if (mars::utils::matchPattern(std::string{"*/"} + constants::kLocalCoordinateGroupName + "/", name) ||
                mars::utils::matchPattern(std::string{"*/"} + constants::kGlobalCoordinateGroupName + "/", name))
            {
                handleCoordinateModification(name, value, configMap);
            }

            // Disable until modification is handled in mars
            dataWidget_->setDisabled(true);
        }

        void DataWidgetWrapper::handleCoordinateModification(const std::string& name, const std::string& value, configmaps::ConfigMap& configMap)
        {
            // Define group node names
            const bool localCoordinatesChanged = mars::utils::matchPattern(std::string{"*/"} + constants::kLocalCoordinateGroupName + "/", name);
            const std::string coordinateGroup = localCoordinatesChanged ? 
                std::string{constants::kLocalCoordinateGroupName} : std::string{constants::kGlobalCoordinateGroupName};
            const std::string positionString = localCoordinatesChanged ? 
                std::string{constants::kLocalPositionName} : std::string{constants::kGlobalPositionName};

            // @rotate: Iff rotate, then not translate
            bool rotate = mars::utils::matchPattern("*rotation/*", name);

            // Handle Rotation conversion
            if(rotate)
            {
                if (mars::utils::matchPattern("*rotation/euler/*", name))
                {
                    // update quaternion from euler
                    mars::utils::sRotation eulerRotation
                    {
                        configMap[coordinateGroup]["rotation"]["euler"]["alpha"],
                        configMap[coordinateGroup]["rotation"]["euler"]["beta"],
                        configMap[coordinateGroup]["rotation"]["euler"]["gamma"]
                    };
                    mars::utils::Quaternion quaternion = mars::utils::eulerToQuaternion(eulerRotation);
                    configmaps::ConfigItem quaternionConfigItem;
                    mars::utils::quaternionToConfigItem(&quaternionConfigItem, &quaternion);
                    configMap[coordinateGroup]["rotation"]["quaternion"].updateMap(quaternionConfigItem);
                }
                else
                {
                    // update euler from quaternion
                    mars::utils::Quaternion quaternion
                    {
                        configMap[coordinateGroup]["rotation"]["quaternion"]["w"],
                        configMap[coordinateGroup]["rotation"]["quaternion"]["x"],
                        configMap[coordinateGroup]["rotation"]["quaternion"]["y"],
                        configMap[coordinateGroup]["rotation"]["quaternion"]["z"]
                    };
                    mars::utils::sRotation eulerRotation = mars::utils::quaternionTosRotation(quaternion);
                    configmaps::ConfigItem eulerConfigItem;
                    eulerConfigItem["alpha"] = eulerRotation.alpha;
                    eulerConfigItem["beta"]  = eulerRotation.beta;
                    eulerConfigItem["gamma"] = eulerRotation.gamma; 
                    configMap[coordinateGroup]["rotation"]["euler"].updateMap(eulerConfigItem);
                }
                dataWidget_->updateConfigMap(*currentNodeName_, configMap);
            }

            // Propagate change
            const base::Position translation
            {
                configMap[coordinateGroup][positionString]["x"],
                configMap[coordinateGroup][positionString]["y"],
                configMap[coordinateGroup][positionString]["z"]
            };
            const base::Orientation orientation
            {
                configMap[coordinateGroup]["rotation"]["quaternion"]["w"],
                configMap[coordinateGroup]["rotation"]["quaternion"]["x"],
                configMap[coordinateGroup]["rotation"]["quaternion"]["y"],
                configMap[coordinateGroup]["rotation"]["quaternion"]["z"]
            };
            const envire::core::Transform newTransform{translation, orientation};
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};
            if(!propagateTransformation(origin, target, newTransform, localCoordinatesChanged, rotate))
            {
                envireGraph_->setEdgeProperty(origin, target, newTransform);
            }
        }

        bool DataWidgetWrapper::propagateTransformation(
            const envire::core::FrameId& origin, const envire::core::FrameId& target, const envire::core::Transform& newTransform,
            bool localCoordinatesChanged, bool rotate)
        {
            const bool translate = !rotate;
            const mars::interfaces::AbsolutePose* globalPose = getAbsolutePose(target);
            const envire::core::Transform& localTransform = envireGraph_->getEdgeProperty(origin, target);
            const base::Position oldTranslation = localCoordinatesChanged ? localTransform.transform.translation : globalPose->position;
            const base::Quaterniond oldRotation = localCoordinatesChanged ? localTransform.transform.orientation : globalPose->rotation;

            std::shared_ptr<mars::interfaces::SubControlCenter> subControlCenter = getSubControlCenter(target);
            if (!subControlCenter)
            {
                // There is no physics simulation if there is no subControlCenter managing the frame
                return false;
            }

            std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject = subControlCenter->physics->getFrame(target);
            if (!changedDynamicObject)
            {
                // The frame has no dynamic object
                return false;
            }

            const mars::utils::Vector zero{0.0, 0.0, 0.0};
            mars::utils::Vector position;
            const auto translationDifference = newTransform.transform.translation - oldTranslation;
            const mars::interfaces::AbsolutePose* const parentPose{getAbsolutePose(origin)};
            if (!parentPose)
            {
                throw std::logic_error("Implementation of calculation of parents rotation if parent has no absolute pose missing.");
            }

            /// Local transformation
            if (localCoordinatesChanged)
            {
                // Transform
                if (translate)
                {
                    changedDynamicObject->setPosition(globalPose->position + parentPose->rotation * translationDifference);
                }
                else // rotate
                {
                    changedDynamicObject->setRotation(newTransform.transform.orientation * parentPose->rotation);
                }

                // Reset velocities
                changedDynamicObject->setLinearVelocity(zero);
                changedDynamicObject->setAngularVelocity(zero);
                return true;
            }

            /// Global transformation
            // set up processing pool
            std::vector<std::shared_ptr<mars::interfaces::DynamicObject>> processingPool;
            processingPool.push_back(changedDynamicObject);

            // set up set of already processed objects
            std::set<std::shared_ptr<mars::interfaces::DynamicObject>> processedObjects;

            // Process linked dynamic objects
            mars::utils::Quaternion rotation;
            const auto rotationChange = newTransform.transform.orientation * oldRotation.inverse();
            while(!processingPool.empty())
            {
                // Get next object
                std::shared_ptr<mars::interfaces::DynamicObject>& currentObject = processingPool.back();
                processingPool.pop_back();

                // Transform
                if (translate)
                {
                    currentObject->getPosition(&position);
                    currentObject->setPosition(position + translationDifference);
                }
                else // rotate
                {
                    reinterpret_cast<mars::ode_physics::Frame*>(currentObject.get())->rotateAtPoint(globalPose->position, rotationChange, false);
                }

                // Reset velocities
                currentObject->setLinearVelocity(zero);
                currentObject->setAngularVelocity(zero);

                // Mark processed
                processedObjects.insert(currentObject);

                // Extend processing pool
                for (auto& linkedObject: currentObject->getLinkedFrames())
                {
                    if (processedObjects.find(linkedObject) != processedObjects.end())
                    {
                        // already processed
                        continue;
                    }

                    const auto& it = std::find(processingPool.begin(), processingPool.end(), linkedObject);
                    if (it != processingPool.end())
                    {
                        // already planned for processing
                        continue;
                    }

                    processingPool.push_back(linkedObject);
                }
            }

            return true;
        }

        void DataWidgetWrapper::slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType)
        {
            currentNodeType_ = nodeType;
            currentNodeName_ = frameId.toStdString();
            dataWidget_->setDisabled(true);
            
            std::string debugText = *currentNodeName_;
            switch (nodeType)
            {
                case NodeType::kFrameNode:
                    setupDataWidgetForFrame(envire::core::FrameId{*currentNodeName_}, envire::core::FrameId{parentFrameId.toStdString()});
                    debugText += " (frame node)";
                    break;
                case NodeType::kChildrenGroupNode:
                    debugText += " (children group node)";
                    break;
                case NodeType::kItemGroupNode:
                    debugText += " (item group node)";
                    break;
                case NodeType::kItemTypeGroupNode:
                    debugText += " (item type group node)";
                    break;
                case NodeType::kItemNode:
                    debugText += " (item node)";
                    break;
                default:
                    debugText += " (other node)";
            }
            std::cout << "Item in view selected: " << debugText << std::endl;
        }

        void DataWidgetWrapper::slotValueChanged(std::string name, std::string value)
        {
            if (!currentNodeType_.has_value())
            {
                throw std::logic_error("slotValueChanged called with no node selected.");
            }
            std::cout << "slotValueChanged called; name: " << name << ", value: " << value << std::endl;
            
            switch(*currentNodeType_)
            {
                case NodeType::kFrameNode:
                    modifyForFrame(name, value);
                    break;
                default:
                    throw std::logic_error("value changed not implemented for node type " + static_cast<int>(*currentNodeType_));
            }
            
        }

        void DataWidgetWrapper::slotRefreshValues()
        {
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};
            configMap = setupConfigMapForFrame(target, origin);
            dataWidget_->updateConfigMap(*currentNodeName_, configMap);
            dataWidget_->setEnabled(true);
        }
    } // end namespace entity_view
} // end namespace mars