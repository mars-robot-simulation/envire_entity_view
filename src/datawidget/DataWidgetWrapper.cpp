/**
 * \file DataWidgetWrapper.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - always use braces
 *   - braces start in new line
 *   - indent with four spaces
 */
#include "DataWidgetWrapper.hpp"

// managers
#include <mars_core/MotorManager.hpp>

// mars types
#include <mars_ode_physics/objects/Frame.hpp>
#include <mars_interfaces/sim/CollisionInterface.hpp>
#include <mars_interfaces/sim/JointInterface.h>
#include <mars_interfaces/sensor_bases.h>
#include <mars_core/SimMotor.hpp>

// envire base types
#include <envire_base_types/Link.hpp>
#include <envire_base_types/Inertial.hpp>
#include <envire_base_types/World.hpp>
#include <envire_base_types/geometry/Box.hpp>
#include <envire_base_types/geometry/Capsule.hpp>
#include <envire_base_types/geometry/Cylinder.hpp>
#include <envire_base_types/geometry/Material.hpp>
#include <envire_base_types/geometry/Mesh.hpp>
#include <envire_base_types/geometry/Plane.hpp>
#include <envire_base_types/geometry/Sphere.hpp>
#include <envire_base_types/joints/Continuous.hpp>
#include <envire_base_types/joints/Fixed.hpp>
#include <envire_base_types/joints/Revolute.hpp>
#include <envire_base_types/joints/Prismatic.hpp>
#include <envire_base_types/motors/DC.hpp>
#include <envire_base_types/motors/DirectEffort.hpp>
#include <envire_base_types/motors/PID.hpp>
#include <envire_base_types/sensors/CameraSensor.hpp>
#include <envire_base_types/sensors/RaySensor.hpp>

#include <iostream>
#include <mars_utils/misc.h>

#include "ItemModifier.hpp"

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
            refreshValuesButton_(new QPushButton(this)),
            currentNodeType_(boost::none),
            currentNodeName_(boost::none),
            currentItemPtr_(nullptr)
        {
            refreshValuesButton_->setText("Refresh values");
            QObject::connect(refreshValuesButton_, SIGNAL(released()), this, SLOT(slotRefreshValues()));

            QObject::connect(dataWidget_, SIGNAL(valueChanged(std::string, std::string)), this, SLOT(slotValueChanged(std::string, std::string)));
            dataWidget_->setDisabled(true);
            QVBoxLayout* layout = new QVBoxLayout{this};
            layout->addWidget(refreshValuesButton_);
            layout->addWidget(dataWidget_);
            setLayout(layout);
        }

        envire::core::ItemBase::Ptr DataWidgetWrapper::getItem(const envire::core::FrameId& frameId, std::type_index itemType, boost::uuids::uuid itemUUID)
        {
            const envire::core::Frame::ItemList& itemsForType{envireGraph_->getItems(frameId, itemType)};
            for(auto& item : itemsForType)
            {
                if (item->getID() == itemUUID)
                {
                    return item;
                }
            }

            return nullptr;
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
            globalCoordinateConfigItem[constants::kGlobalPositionName] = mars::utils::vectorToConfigItem(absolutePose->position);
            globalCoordinateConfigItem["rotation"] = mars::utils::quaternionToConfigItem(absolutePose->rotation, true);
            map[constants::kGlobalCoordinateGroupName] = globalCoordinateConfigItem;
            //  local coordinates
            configmaps::ConfigItem localCoordinateConfigItem;
            const envire::core::Transform& transformation = envireGraph_->getTransform(parentFrameId, childFrameId);
            localCoordinateConfigItem[constants::kLocalPositionName] = mars::utils::vectorToConfigItem(transformation.transform.translation); 
            localCoordinateConfigItem["rotation"] = mars::utils::quaternionToConfigItem(transformation.transform.orientation, true);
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
        }

        void DataWidgetWrapper::setupDataWidgetForItem(
            const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId, boost::uuids::uuid itemUUID)
        {
            currentItemPtr_ = getItem(childFrameId, *currentItemType_, itemUUID);
            dataWidget_->setEnabled(true);


            configmaps::ConfigMap map = setupConfigMapForItem(childFrameId, parentFrameId, *currentItemType_);
            dataWidget_->setConfigMap(*currentNodeName_, map);
        }

        configmaps::ConfigMap DataWidgetWrapper::setupConfigMapForItem(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId, std::type_index itemType)
        {
            configmaps::ConfigMap map;
            map["frameID"] = static_cast<std::string>(childFrameId);

            const std::string editPatternBasePath = std::string{"../"} + *currentNodeName_ + std::string{"/"};
            // TODO: Factor out based on origin of items
            // mars types
            if (itemType == std::type_index{typeid(envire::core::Item<mars::interfaces::JointInterfaceItem>)})
            {
                const mars::interfaces::JointInterfaceItem dataItem =
                    boost::dynamic_pointer_cast<envire::core::Item<mars::interfaces::JointInterfaceItem>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem.jointInterface->getEditPattern(editPatternBasePath));
                map.append(dataItem.jointInterface->getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<mars::interfaces::CollisionInterfaceItem>)})
            {
                const mars::interfaces::CollisionInterfaceItem dataItem =
                    boost::dynamic_pointer_cast<envire::core::Item<mars::interfaces::CollisionInterfaceItem>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem.collisionInterface->getEditPattern(editPatternBasePath));
                map.append(dataItem.collisionInterface->getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::interfaces::SubControlCenter>>)})
            {
                const std::shared_ptr<mars::interfaces::SubControlCenter> dataItem = 
                    boost::dynamic_pointer_cast<envire::core::Item<std::shared_ptr<mars::interfaces::SubControlCenter>>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem->getEditPattern(editPatternBasePath));
                map.append(dataItem->getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<mars::interfaces::AbsolutePose>)})
            {
                const mars::interfaces::AbsolutePose dataItem = 
                    boost::dynamic_pointer_cast<envire::core::Item<mars::interfaces::AbsolutePose>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem.getEditPattern(editPatternBasePath));
                map.append(dataItem.getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<mars::interfaces::DynamicObjectItem>)})
            {
                const mars::interfaces::DynamicObjectItem dataItem = 
                    boost::dynamic_pointer_cast<envire::core::Item<mars::interfaces::DynamicObjectItem>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem.dynamicObject->getEditPattern(editPatternBasePath));
                map.append(dataItem.dynamicObject->getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::core::SimMotor>>)})
            {
                const std::shared_ptr<mars::core::SimMotor> dataItem = 
                    boost::dynamic_pointer_cast<envire::core::Item<std::shared_ptr<mars::core::SimMotor>>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem->getEditPattern(editPatternBasePath));
                map.append(dataItem->getConfigMap());
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::interfaces::BaseSensor>>)})
            {
                const std::shared_ptr<mars::interfaces::BaseSensor> dataItem = 
                    boost::dynamic_pointer_cast<envire::core::Item<std::shared_ptr<mars::interfaces::BaseSensor>>>(currentItemPtr_)->getData();
                dataWidget_->setEditPattern(dataItem->getEditPattern(editPatternBasePath));
                map.append(dataItem->getConfigMap());
            }
            // envire_base_types
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::Inertial>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::Link>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::World>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Box>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Capsule>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Cylinder>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Material>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Mesh>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Plane>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::geometry::Sphere>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::joints::Continuous>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::joints::Fixed>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::joints::Prismatic>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::joints::Revolute>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::motors::DC>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::motors::DirectEffort>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::motors::PID>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::sensors::CameraSensor>(itemType, map)) {}
            else if (tryAppendingConfigMapForEnvireBaseType<envire::base_types::sensors::RaySensor>(itemType, map)) {}
            else 
            {
                // unhandled item type
            }
            // TODO: Set edit pattern for envire base types

            return map;
        }

        void DataWidgetWrapper::modifyForItem(const std::string& name, std::string& value, std::type_index itemType)
        {
            configmaps::ConfigMap configMap{dataWidget_->getConfigMap()};
            if (itemType == std::type_index(typeid(envire::core::Item<mars::interfaces::JointInterfaceItem>)))
            {
                mars::interfaces::JointInterfaceItem jointInterfaceItem = 
                    reinterpret_cast<envire::core::Item<mars::interfaces::JointInterfaceItem>*>(currentItemPtr_.get())->getData();
                jointInterfaceItem.jointInterface->edit(name, value);
            }
            else if (itemType == std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::core::SimMotor>>)})
            {
                std::shared_ptr<mars::core::SimMotor> dataItem = 
                    reinterpret_cast<envire::core::Item<std::shared_ptr<mars::core::SimMotor>>*>(currentItemPtr_.get())->getData();
                const auto motorID = controlCenter_->motors->getID(dataItem->getName());
                controlCenter_->motors->edit(motorID, name, value);
            }
        }

        void DataWidgetWrapper::handleCoordinateModification(const std::string& name, const std::string& value, configmaps::ConfigMap& configMap)
        {
            // Define group node names
            const bool localCoordinatesChanged = mars::utils::matchPattern(std::string{"*/"} + constants::kLocalCoordinateGroupName + "/", name);
            const std::string coordinateGroup = localCoordinatesChanged ? 
                std::string{constants::kLocalCoordinateGroupName} : std::string{constants::kGlobalCoordinateGroupName};
            const std::string positionString = localCoordinatesChanged ? 
                std::string{constants::kLocalPositionName} : std::string{constants::kGlobalPositionName};

            // @rotate: rotate==!translate
            bool rotate = mars::utils::matchPattern("*rotation/*", name);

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
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};
            bool dynamicModificationSuccessful = setTransformDynamic(origin, target, translation, orientation, localCoordinatesChanged, rotate);

            if(!dynamicModificationSuccessful)
            {
                envireGraph_->setEdgeProperty(origin, target, envire::core::Transform{translation, orientation});
            }
        }

        bool DataWidgetWrapper::setTransformDynamic(const envire::core::FrameId& origin, const envire::core::FrameId& target, 
            const base::Position& newTranslation, const base::Orientation& newRotation, bool local, bool rotate)
        {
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

            if (local)
            {            
                if (!rotate) // translate
                {
                    setLocalTranslationDynamic(origin, target, newTranslation, changedDynamicObject);
                }
                else // rotate
                {
                    setLocalRotationDynamic(origin, target, newRotation, changedDynamicObject);
                }
            }
            else // global
            {
                setGlobalTransformDynamic(origin, target, newTranslation, newRotation, changedDynamicObject, rotate);
            }

            return true;
        }

        void DataWidgetWrapper::setLocalTranslationDynamic(
            const envire::core::FrameId& origin, const envire::core::FrameId& target, 
            const base::Position& newTranslation, std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject)
        {
            // Calculate translation difference
            const envire::core::Transform localTransform{envireGraph_->getEdgeProperty(origin, target)};
            const base::Position& oldTranslation{localTransform.transform.translation};
            const auto translationDifference = newTranslation - oldTranslation;
            const mars::interfaces::AbsolutePose* const parentPose{getAbsolutePose(origin)};
            if (!parentPose)
            {
                throw std::logic_error("Implementation of calculation of parents rotation if parent has no absolute pose missing.");
            }
            const auto globalTranslationDifference = parentPose->rotation * translationDifference;

            // Set new position
            const mars::interfaces::AbsolutePose* const globalPose{getAbsolutePose(target)};
            changedDynamicObject->setPosition(globalPose->position + globalTranslationDifference);

            // Reset velocities
            const mars::utils::Vector zero{0.0, 0.0, 0.0};
            changedDynamicObject->setLinearVelocity(zero);
            changedDynamicObject->setAngularVelocity(zero);

            // update config map
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();
            configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["x"] = 
                double(configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["x"]) + globalTranslationDifference.x();
            configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["y"] = 
                double(configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["y"]) + globalTranslationDifference.y();
            configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["z"] = 
                double(configMap[constants::kGlobalCoordinateGroupName][constants::kGlobalPositionName]["z"]) + globalTranslationDifference.z();
            dataWidget_->updateConfigMap(*currentNodeName_, configMap);
        }

        void DataWidgetWrapper::setLocalRotationDynamic(
            const envire::core::FrameId& origin, const envire::core::FrameId& target, 
            const base::Orientation& newRotation, std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject)
        {
            // Set new rotation
            const mars::interfaces::AbsolutePose* const parentPose{getAbsolutePose(origin)};
            if (!parentPose)
            {
                throw std::logic_error("Implementation of calculation of parents rotation if parent has no absolute pose missing.");
            }
            const auto newGlobalRotation = newRotation * parentPose->rotation;
            changedDynamicObject->setRotation(newGlobalRotation);

            // Reset velocities
            const mars::utils::Vector zero{0.0, 0.0, 0.0};
            changedDynamicObject->setLinearVelocity(zero);
            changedDynamicObject->setAngularVelocity(zero);

            // update config map
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();
            configMap[constants::kGlobalCoordinateGroupName]["rotation"] = mars::utils::quaternionToConfigItem(newGlobalRotation, true);
            dataWidget_->updateConfigMap(*currentNodeName_, configMap);
        }

        void DataWidgetWrapper::setGlobalTransformDynamic(
            const envire::core::FrameId& origin, const envire::core::FrameId& target, 
            const base::Position& newTranslation, const base::Orientation& newRotation,
            std::shared_ptr<mars::interfaces::DynamicObject> changedDynamicObject, bool rotate)
        {
            const mars::interfaces::AbsolutePose* const globalPose{getAbsolutePose(target)};
            // Calculate translation difference
            const base::Position& oldTranslation{globalPose->position};
            const auto globalTranslationDifference = newTranslation - oldTranslation;

            // Calculate rotation change
            const base::Quaterniond& oldRotation{globalPose->rotation};
            const auto rotationChange = newRotation * oldRotation.inverse();

            // Set up processing pool
            std::vector<std::shared_ptr<mars::interfaces::DynamicObject>> processingPool;
            processingPool.push_back(changedDynamicObject);

            // set up set of already processed objects
            std::set<std::shared_ptr<mars::interfaces::DynamicObject>> processedObjects;

            // Process linked dynamic objects
            const mars::utils::Vector zero{0.0, 0.0, 0.0};
            mars::utils::Vector position;
            while(!processingPool.empty())
            {
                // Get next object
                std::shared_ptr<mars::interfaces::DynamicObject>& currentObject = processingPool.back();
                processingPool.pop_back();

                // Set new transformation
                if (!rotate) // translate
                {
                    currentObject->getPosition(&position);
                    currentObject->setPosition(position + globalTranslationDifference);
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

            // update config map
            const mars::interfaces::AbsolutePose* const parentPose{getAbsolutePose(origin)};
            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();

            const auto localTranslationDifference = parentPose->rotation.inverse() * globalTranslationDifference;
            configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["x"] = 
                double(configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["x"]) + localTranslationDifference.x();
            configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["y"] = 
                double(configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["y"]) + localTranslationDifference.y();
            configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["z"] = 
                double(configMap[constants::kLocalCoordinateGroupName][constants::kLocalPositionName]["z"]) + localTranslationDifference.z();
            dataWidget_->updateConfigMap(*currentNodeName_, configMap);
        }

        void DataWidgetWrapper::slotSelectedItem(
            QString frameId, QString parentFrameId, NodeType nodeType, boost::optional<std::type_index> itemType, 
            boost::optional<boost::uuids::uuid> itemUUID, boost::optional<std::string> itemName)
        {
            currentNodeType_ = nodeType;
            currentNodeName_ = boost::none;
            currentItemType_ = boost::none;
            currentItemPtr_ = nullptr;
            dataWidget_->setDisabled(true);
            refreshValuesButton_->setDisabled(true);

            const envire::core::FrameId currentNodeFrameId{frameId.toStdString()};
            const envire::core::FrameId parentNodeFrameId{parentFrameId.toStdString()};

            std::string debugText{currentNodeFrameId};
            switch (nodeType)
            {
                case NodeType::kFrameNode:
                    refreshValuesButton_->setEnabled(true);
                    currentNodeName_ = frameId.toStdString();
                    setupDataWidgetForFrame(currentNodeFrameId, parentNodeFrameId);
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
                    assert(itemUUID.has_value());
                    assert(itemType.has_value());
                    assert(itemName.has_value());
                    currentNodeName_ = *itemName;
                    currentItemType_ = itemType;
                    setupDataWidgetForItem(currentNodeFrameId, parentNodeFrameId, *itemUUID);
                    debugText += " (item node); UUID: " + boost::uuids::to_string(*itemUUID);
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
                case NodeType::kItemNode:
                    if (!currentItemType_.has_value())
                    {
                        throw std::logic_error("slotValueChanged called to change an item with no item type set.");
                    }
                    modifyForItem(name, value, *currentItemType_);
                    break;
                default:
                    throw std::logic_error("value changed not implemented for node type " + static_cast<int>(*currentNodeType_));
            }
            
        }

        void DataWidgetWrapper::slotRefreshValues()
        {
            if (!dataWidget_->isEnabled() || !currentNodeName_.has_value() || !currentNodeType_.has_value())
            {
                return;
            }

            configmaps::ConfigMap configMap = dataWidget_->getConfigMap();
            const auto& origin = envire::core::FrameId{static_cast<std::string>(configMap["parent frameID"])};
            const auto& target = envire::core::FrameId{static_cast<std::string>(configMap["frameID"])};

            switch(*currentNodeType_)
            {
                case NodeType::kFrameNode:
                    configMap = setupConfigMapForFrame(target, origin);
                    dataWidget_->updateConfigMap(*currentNodeName_, configMap);
                    dataWidget_->setEnabled(true);
                    break;
                default:
                    throw std::logic_error("Not implemented");
            }
        }
    } // end namespace entity_view
} // end namespace mars