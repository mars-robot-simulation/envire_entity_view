/**
 * \file FrameTreeNode.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - always use braces
 *   - braces start in new line
 *   - indent with four spaces
 */
#include "FrameTreeNode.hpp"

/// Item Types
// Item containers
#include <envire_core/items/ItemBase.hpp>
#include <envire_core/items/Item.hpp>
// envire base types
#include <envire_types/Link.hpp>
#include <envire_types/Inertial.hpp>
#include <envire_types/World.hpp>
#include <envire_types/geometry/Box.hpp>
#include <envire_types/geometry/Capsule.hpp>
#include <envire_types/geometry/Cylinder.hpp>
#include <envire_types/geometry/Material.hpp>
#include <envire_types/geometry/Mesh.hpp>
#include <envire_types/geometry/Plane.hpp>
#include <envire_types/geometry/Sphere.hpp>
#include <envire_types/joints/Continuous.hpp>
#include <envire_types/joints/Fixed.hpp>
#include <envire_types/joints/Revolute.hpp>
#include <envire_types/joints/Prismatic.hpp>
#include <envire_types/motors/DC.hpp>
#include <envire_types/motors/DirectEffort.hpp>
#include <envire_types/motors/PID.hpp>
#include <envire_types/sensors/CameraSensor.hpp>
#include <envire_types/sensors/RaySensor.hpp>
#include <envire_types/sensors/RotatingRaySensor.hpp>
#include <envire_types/sensors/Joint6DOFSensor.hpp>
// mars core
#include <mars_core/SimMotor.hpp>
// mars ode collisions
#include <mars_ode_collision/CollisionSpace.hpp>
// mars interfaces
#include <mars_interfaces/sim/AbsolutePose.hpp>
#include <mars_interfaces/sim/CollisionInterface.hpp>
#include <mars_interfaces/sim/ControlCenter.h>
#include <mars_interfaces/sim/DynamicObject.hpp>
#include <mars_interfaces/sim/JointInterface.h>
#include <mars_interfaces/sim/ContactPluginInterface.hpp>
#include <mars_interfaces/sim/ItemPlugin.hpp>
#include <mars_interfaces/sensor_bases.h>


namespace mars
{
    namespace entity_view
    {
        const std::unordered_map<std::type_index, const std::string> kItemTypeNames = 
        {
            // envire base types
            {std::type_index{typeid(envire::core::Item<envire::types::Link>)}, "Link (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::Inertial>)}, "Inertial (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::World>)}, "World (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Box>)}, "Geometry Box (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Capsule>)}, "Geometry Capsule (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Cylinder>)}, "Geometry Cylinder (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Material>)}, "Geometry Material (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Mesh>)}, "Geometry Mesh (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Plane>)}, "Geometry Plane (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::geometry::Sphere>)}, "Geometry Sphere (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::joints::Continuous>)}, "Joint Continuous (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::joints::Fixed>)}, "Joint Fixed (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::joints::Revolute>)}, "Joint Revolute (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::joints::Prismatic>)}, "Joint Prismatic (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::motors::DC>)}, "Motor DC (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::motors::DirectEffort>)}, "Motor Direct Effort (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::motors::PID>)}, "Motor PID (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::sensors::CameraSensor>)}, "Sensor Camera (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::sensors::RaySensor>)}, "Sensor RaySensor (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::sensors::RotatingRaySensor>)}, "Sensor RotatingRaySensor (EnviRe)"},
            {std::type_index{typeid(envire::core::Item<envire::types::sensors::Joint6DOFSensor>)}, "Joint 6 DOF Sensor (EnviRe)"},
            // mars core
            {std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::core::SimMotor>>)}, "SimMotor"},
            // mars ode collisions
            {std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::ode_collision::Object>>)}, "Collision Object"},
            // mars interfaces
            {std::type_index{typeid(envire::core::Item<mars::interfaces::AbsolutePose>)}, "Absolute Pose"},
            {std::type_index{typeid(envire::core::Item<mars::interfaces::CollisionInterfaceItem>)}, "Collision Space"},
            {std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::interfaces::SubControlCenter>>)}, "Sub Control Center"},
            {std::type_index{typeid(envire::core::Item<mars::interfaces::DynamicObjectItem>)}, "Dynamic Object"},
            {std::type_index{typeid(envire::core::Item<mars::interfaces::JointInterfaceItem>)}, "Joint"},
            {std::type_index{typeid(envire::core::Item<mars::interfaces::ContactPluginInterfaceItem>)}, "Contact Plugin"},
            {std::type_index{typeid(envire::core::Item<mars::interfaces::ItemPluginItem>)}, "Item Plugin"},
            {std::type_index{typeid(envire::core::Item<std::shared_ptr<mars::interfaces::BaseSensor>>)}, "Sensor"}
        };

        FrameTreeNode::FrameTreeNode(
                const envire::core::FrameId& frameId, 
                const envire::core::EnvireGraph& envireGraph, 
                NodeType nodeType,
                boost::optional<std::type_index> itemType,
                boost::optional<boost::uuids::uuid> itemUuid,
                boost::optional<std::string> itemName) :
            nodeType_(nodeType),
            frameId_(frameId),
            parent_(nullptr),
            childrenGroupNode_(nullptr),
            itemGroupNode_(nullptr),
            itemType_(itemType),
            itemUUID_(itemUuid),
            itemName_(itemName)
        {
            switch (nodeType)
            {
            case NodeType::kFrameNode:
                addFrameSubNodes(frameId, envireGraph);
                addItemNodes(envireGraph);
                break;
            case NodeType::kItemTypeGroupNode:
                assert(itemType_.has_value());
                break;
            case NodeType::kItemNode:
                assert(itemType_.has_value());
                assert(itemUUID_.has_value());
                break;
            default:
                break;
            }
        }

        FrameTreeNode::~FrameTreeNode()
        {
            for(auto& child: children_)
            {
                if(child)
                {
                    delete child;
                }
            }
        }

        void FrameTreeNode::appendChild(FrameTreeNode* child)
        {
            if (isFrame() && child->isFrame())
            {
                childrenGroupNode_->appendChild(child);
                return;
            }

            child->parent_ = this;
            children_.push_back(child);
        }

        FrameTreeNode* FrameTreeNode::child(int row)
        {
            if (row < 0 || row >= children_.size())
            {
                return nullptr;
            }

            return children_[row];
        }

        FrameTreeNode* FrameTreeNode::parent()
        {
            return parent_;
        }

        int FrameTreeNode::row() const
        {
            if(isRoot())
            {
                return 0;
            }

            return parent_->children_.indexOf(const_cast<FrameTreeNode*>(this));
        }

        int FrameTreeNode::childrenCount() const
        {
            return children_.size();
        }

        QVector<FrameTreeNode*> FrameTreeNode::children()
        {
            return children_;
        }

        bool FrameTreeNode::isRoot() const
        {
            // TODO: This only works after this is appended to another node! Not alreaddy on construction!
            return parent_ == nullptr;
        }

        void FrameTreeNode::setParent(FrameTreeNode* parent)
        {
            parent_ = parent;
        }

        const QString FrameTreeNode::displayName() const
        {
            std::string name;
            switch(getNodeType())
            {
                case NodeType::kFrameNode:
                    name = std::string{getFrameId()};
                    break;
                case NodeType::kChildrenGroupNode:
                    name = std::string{"children"};
                    name += " (" + std::to_string(childrenCount()) + ")";
                    break;
                case NodeType::kItemGroupNode:
                    name = std::string{"items"};
                    name += " (" + std::to_string(childrenCount()) + ")";
                    break;
                case NodeType::kItemTypeGroupNode:
                    try 
                    {
                        name = kItemTypeNames.at(*itemType_);
                    }
                    catch(...)
                    {
                        // TODO: Add log warning for missing type name
                        name = std::string{itemType_->name()};
                    }
                    name += " (" + std::to_string(childrenCount()) + ")";
                    break;
                case NodeType::kItemNode:
                    name = *getItemName();
                    break;
                default:
                    throw std::logic_error("Not implemented yet");
            }

            return QString::fromStdString(name);
        }

        const envire::core::FrameId& FrameTreeNode::getFrameId() const
        {
            return frameId_;
        }

        boost::optional<const envire::core::FrameId&> FrameTreeNode::getParentFrameId() const
        {
            // Find frame node
            FrameTreeNode* current = const_cast<FrameTreeNode*>(this);
            while(current->getNodeType() != NodeType::kFrameNode)
            {
                current = current->parent();
            }

            // Frame Node is root? No parent!
            if (current->isRoot())
            {
                return boost::none;
            }

            // Structure nodes of frame will have frame id set to parent frame node. TODO: Unit test this!
            return current->parent()->getFrameId();
        }

        NodeType FrameTreeNode::getNodeType() const
        {
            return nodeType_;
        }

        bool FrameTreeNode::isFrame() const
        {
            return getNodeType() == NodeType::kFrameNode;
        }

        boost::optional<std::type_index> FrameTreeNode::getItemType() const
        {
            NodeType nodeType{getNodeType()};
            if (nodeType != NodeType::kItemNode && nodeType != NodeType::kItemTypeGroupNode)
            {
                return boost::none;
            }

            return itemType_;
        }

        boost::optional<boost::uuids::uuid> FrameTreeNode::getItemUUID() const
        {
            if (getNodeType() != NodeType::kItemNode)
            {
                return boost::none;
            }

            return itemUUID_;
        }

        boost::optional<std::string> FrameTreeNode::getItemName() const
        {
            if (getNodeType() != NodeType::kItemNode)
            {
                return boost::none;
            }

            return itemName_.has_value() ? *itemName_ : boost::uuids::to_string(*itemUUID_);
        }

        void FrameTreeNode::addFrameSubNodes(const envire::core::FrameId& frameId, const envire::core::EnvireGraph& envireGraph)
        {
            itemGroupNode_ = new FrameTreeNode{frameId, envireGraph, NodeType::kItemGroupNode};
            appendChild(itemGroupNode_);

            childrenGroupNode_ = new FrameTreeNode{frameId, envireGraph, NodeType::kChildrenGroupNode};
            appendChild(childrenGroupNode_);
        }

        void FrameTreeNode::addItemNodes(const envire::core::EnvireGraph& envireGraph)
        {
            const std::vector<std::type_index>& itemTypes = envireGraph.getItemTypes(frameId_);
            for (const auto& itemType : itemTypes)
            {
                // Try to prepare item type name
                boost::optional<std::string> itemTypeName;
                try 
                {
                    itemTypeName = kItemTypeNames.at(itemType);
                }
                catch(...)
                {
                    itemTypeName = boost::none;
                }

                // Add items for current type as children item group node
                const envire::core::Frame::ItemList& items = envireGraph.getItems(frameId_, itemType);
                for (const auto& item : items)
                {
                    boost::optional<std::string> itemName = itemTypeName.has_value() ? boost::optional<std::string>{*itemTypeName} : boost::none;
                    itemGroupNode_->appendChild(
                        new FrameTreeNode{frameId_, envireGraph, NodeType::kItemNode, itemType, item->getID(), itemName});
                }
            }
        }
    } // end namespace entity_view
} // end namespace mars