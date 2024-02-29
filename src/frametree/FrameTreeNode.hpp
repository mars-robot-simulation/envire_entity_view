/**
 * \file FrameTreeNode.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QVector>
#include <QString>

#include <envire_core/graph/EnvireGraph.hpp>
#include <envire_core/items/ItemBase.hpp>
#include <envire_core/items/Frame.hpp>
#include <envire_core/items/Item.hpp>

/// Item Types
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


namespace mars
{
    namespace entity_view
    {
        enum class NodeType 
        {
            kFrameNode = 10,
            kChildrenGroupNode = 30,
            kItemGroupNode = 40,
            kItemTypeGroupNode = 45,
            kItemNode = 50
        };

        static std::unordered_map<std::type_index, std::string> const kItemTypeNames = 
        {
            // envire base types
            {std::type_index(typeid(envire::core::Item<envire::base_types::Link>)), "Link (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::Inertial>)), "Inertial (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::World>)), "World (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Box>)), "Geometry Box (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Capsule>)), "Geometry Capsule (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Cylinder>)), "Geometry Cylinder (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Material>)), "Geometry Material (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Mesh>)), "Geometry Mesh (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Plane>)), "Geometry Plane (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::geometry::Sphere>)), "Geometry Sphere (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::joints::Continuous>)), "Joint Continuous (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::joints::Fixed>)), "Joint Fixed (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::joints::Revolute>)), "Joint Revolute (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::joints::Prismatic>)), "Joint Prismatic (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::motors::DC>)), "Motor DC (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::motors::DirectEffort>)), "Motor Direct Effort (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::motors::PID>)), "Motor PID (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::sensors::CameraSensor>)), "Sensor Camera (EnviRe)"},
            {std::type_index(typeid(envire::core::Item<envire::base_types::sensors::RaySensor>)), "Sensor Ray Sensor (EnviRe)"},
            // mars core
            {std::type_index(typeid(envire::core::Item<std::shared_ptr<mars::core::SimMotor>>)), "SimMotor"},
            // mars ode collisions
            {std::type_index(typeid(envire::core::Item<std::shared_ptr<mars::ode_collision::Object>>)), "Collision Object"},
            // mars interfaces
            {std::type_index(typeid(envire::core::Item<mars::interfaces::AbsolutePose>)), "Absolute Pose"},
            {std::type_index(typeid(envire::core::Item<mars::interfaces::CollisionInterfaceItem>)), "Collision Interface Item"},
            {std::type_index(typeid(envire::core::Item<std::shared_ptr<mars::interfaces::SubControlCenter>>)), "Sub Control Center"},
            {std::type_index(typeid(envire::core::Item<mars::interfaces::DynamicObjectItem>)), "Dynamic Object Item"},
            {std::type_index(typeid(envire::core::Item<mars::interfaces::JointInterfaceItem>)), "Joint Interface Item"}
        };

        class FrameTreeNode
        {
        public:
            FrameTreeNode(
                const envire::core::FrameId& frameId, 
                const envire::core::EnvireGraph& envireGraph,
                NodeType nodeType,
                boost::optional<std::type_index> itemType = boost::none,
                boost::optional<boost::uuids::uuid> itemUuid = boost::none);
            ~FrameTreeNode();

            // --- rule of five ---
            FrameTreeNode(const FrameTreeNode&) = delete;
            void operator=(const FrameTreeNode&) = delete;
            FrameTreeNode(FrameTreeNode&&) = delete;
            void operator=(FrameTreeNode&&) = delete;

            // --- relations ---
            void appendChild(FrameTreeNode* child);
            FrameTreeNode* child(int row);
            FrameTreeNode* parent();
            int row() const;
            int childrenCount() const;
            QVector<FrameTreeNode*> children();
            bool isRoot() const;
            void setParent(FrameTreeNode* parent);

            // --- data ---
            const QString displayName() const;
            const envire::core::FrameId& getFrameId() const;
            boost::optional<const envire::core::FrameId&> getParentFrameId() const;
            NodeType getNodeType() const;
            bool isFrame() const;
        private:
            void addFrameSubNodes(const envire::core::FrameId& frameId, const envire::core::EnvireGraph& envireGraph);
            void addItemNodes(const envire::core::EnvireGraph& envireGraph);

            const NodeType nodeType_;
            const envire::core::FrameId frameId_;
            FrameTreeNode* parent_;
            // @childrenGroupNode: Used as parent for child frame nodes to add layes in tree view
            FrameTreeNode* childrenGroupNode_;
            FrameTreeNode* itemGroupNode_;
            QVector<FrameTreeNode*> children_;

            // kItemNode details
            boost::optional<std::type_index> itemType_;
            boost::optional<boost::uuids::uuid> itemUuid_;
        };
    } // end namespace entity_view
} // end namespace mars