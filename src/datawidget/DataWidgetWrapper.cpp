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


namespace mars
{
    namespace entity_view
    {
        DataWidgetWrapper::DataWidgetWrapper(QWidget* parent, mars::interfaces::ControlCenter* const controlCenter) :
            QWidget(parent),
            envireGraph_(mars::interfaces::ControlCenter::envireGraph),
            controlCenter_(controlCenter),
            dataWidget_(new mars::config_map_gui::DataWidget{this, nullptr, true}),
            currentNodeType_(boost::none),
            currentNodeName_(boost::none)
        {
            QObject::connect(dataWidget_, SIGNAL(valueChanged(std::string, std::string)), this, SLOT(slotValueChanged(std::string, std::string)));
            dataWidget_->setDisabled(true);
            QVBoxLayout* layout = new QVBoxLayout{this};
            layout->addWidget(dataWidget_);
            setLayout(layout);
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

        void DataWidgetWrapper::setupForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId)
        {
            // root frame
            if (childFrameId == parentFrameId)
            {
                return;
            }

            dataWidget_->setEnabled(true);
            dataWidget_->setEditPattern(std::vector<std::string>{
                "../" + *currentNodeName_ + "/translation/*",
                "../" + *currentNodeName_ + "/rotation/*"
            });

            // setup config map
            configmaps::ConfigMap map;
            const envire::core::Transform& transformation = envireGraph_->getTransform(parentFrameId, childFrameId);
            //  frameIds
            map["frameID"] = static_cast<std::string>(childFrameId);
            map["parent frameID"] = static_cast<std::string>(parentFrameId);
            //  translation
            configmaps::ConfigItem positionConfigItem;
            mars::utils::Vector positionVector = static_cast<mars::utils::Vector>(transformation.transform.translation);
            mars::utils::vectorToConfigItem(&positionConfigItem, &positionVector);
            map["translation"] = positionConfigItem;
            //  rotation quaternion
            configmaps::ConfigItem rotationConfigItem;
            mars::utils::Quaternion rotationTensor = static_cast<mars::utils::Quaternion>(transformation.transform.orientation);
            mars::utils::quaternionToConfigItem(&rotationConfigItem, &rotationTensor);
            map["rotation"] = rotationConfigItem;
            //  rotation euler
            configmaps::ConfigItem eulerConfigItem;
            mars::utils::sRotation eulerRotation = mars::utils::quaternionTosRotation(rotationTensor);
            eulerConfigItem["alpha"] = eulerRotation.alpha;
            eulerConfigItem["beta"] = eulerRotation.beta;
            eulerConfigItem["gamma"] = eulerRotation.gamma; 
            map["rotation"].appendMap(eulerConfigItem);

            dataWidget_->setConfigMap(*currentNodeName_, map);
        }

        void DataWidgetWrapper::updateForFrame(const std::string& name, const std::string& value)
        {
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();

            // Handle Rotation conversion
            if(mars::utils::matchPattern("*rotation/", name))
            {
                if (mars::utils::matchPattern("*rotation/alpha", name) || 
                    mars::utils::matchPattern("*rotation/beta", name) ||
                    mars::utils::matchPattern("*rotation/gamma", name))
                {
                    // update quaternion from euler
                    mars::utils::sRotation eulerRotation;
                    eulerRotation.alpha = configMap["rotation"]["alpha"];
                    eulerRotation.beta = configMap["rotation"]["beta"];
                    eulerRotation.gamma = configMap["rotation"]["gamma"];
                    mars::utils::Quaternion quaternion = mars::utils::eulerToQuaternion(eulerRotation);
                    configmaps::ConfigItem quaternionConfigItem;
                    mars::utils::quaternionToConfigItem(&quaternionConfigItem, &quaternion);
                    configMap["rotation"].updateMap(quaternionConfigItem);
                }
                else
                {
                    // update euler from quaternion
                    mars::utils::Quaternion quaternion;
                    quaternion.x() = configMap["rotation"]["x"];
                    quaternion.y() = configMap["rotation"]["y"];
                    quaternion.z() = configMap["rotation"]["z"];
                    quaternion.w() = configMap["rotation"]["w"];
                    mars::utils::sRotation eulerRotation = mars::utils::quaternionTosRotation(quaternion);
                    configmaps::ConfigItem eulerConfigItem;
                    eulerConfigItem["alpha"] = eulerRotation.alpha;
                    eulerConfigItem["beta"] = eulerRotation.beta;
                    eulerConfigItem["gamma"] = eulerRotation.gamma; 
                    configMap["rotation"].updateMap(eulerConfigItem);
                }
                dataWidget_->updateConfigMap(*currentNodeName_, configMap);
            }

            // Propagate change
            const base::Position translation
            {
                configMap["translation"]["x"],
                configMap["translation"]["y"],
                configMap["translation"]["z"]
            };
            const base::Orientation orientation
            {
                configMap["rotation"]["x"],
                configMap["rotation"]["y"],
                configMap["rotation"]["z"],
                configMap["rotation"]["w"]
            };
            const envire::core::Transform transform{translation, orientation};
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};
            const base::Position oldTranslation = envireGraph_->getEdgeProperty(origin, target).transform.translation;

            if (!propagateTransformationToPhysics(origin, target, transform.transform.translation - oldTranslation))
            {
                envireGraph_->setEdgeProperty(origin, target, transform);
            }
        }

        bool DataWidgetWrapper::propagateTransformationToPhysics(const envire::core::FrameId& origin, const envire::core::FrameId& target, const base::Position& translationChange)
        {
            std::shared_ptr<mars::interfaces::SubControlCenter> subControlCenter = getSubControlCenter(target);
            if (!subControlCenter)
            {
                // There is no physics simulation if there is no subControlCenter managing the frame
                return false;
            }

            std::shared_ptr<mars::interfaces::DynamicObject> dynamicObject = subControlCenter->physics->getFrame(target);
            if (!dynamicObject)
            {
                // The frame is not physically simulated
                return false;
            }

            // set up processing pool
            std::vector<std::shared_ptr<mars::interfaces::DynamicObject>> processingPool;
            processingPool.push_back(dynamicObject);

            const mars::utils::Vector zero{0.0, 0.0, 0.0};
            std::set<std::shared_ptr<mars::interfaces::DynamicObject>> processedObjects;
            mars::utils::Vector p;
            while(!processingPool.empty())
            {
                auto& currentObject = processingPool.back();
                processingPool.pop_back();
                currentObject->getPosition(&p);
                currentObject->setPosition(p + translationChange);
                currentObject->setLinearVelocity(zero);
                currentObject->setAngularVelocity(zero);
                processedObjects.insert(currentObject);
                for (auto& linkedObject: currentObject->getLinkedFrames())
                {
                    if (processedObjects.find(linkedObject) != processedObjects.end())
                    {
                        continue;
                    }

                    const auto& it = std::find(processingPool.begin(), processingPool.end(), linkedObject);
                    if (it != processingPool.end())
                    {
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
                    setupForFrame(envire::core::FrameId{*currentNodeName_}, envire::core::FrameId{parentFrameId.toStdString()});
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
                    updateForFrame(name, value);
                    break;
                default:
                    throw std::logic_error("value changed not implemented for node type " + static_cast<int>(*currentNodeType_));
            }
            
        }

    } // end namespace entity_view
} // end namespace mars