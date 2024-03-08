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
#include <envire_core/items/Frame.hpp>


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

        extern const std::unordered_map<std::type_index, const std::string> kItemTypeNames;

        class FrameTreeNode
        {
        public:
            FrameTreeNode(
                const envire::core::FrameId& frameId, 
                const envire::core::EnvireGraph& envireGraph,
                NodeType nodeType,
                boost::optional<std::type_index> itemType = boost::none,
                boost::optional<boost::uuids::uuid> itemUuid = boost::none,
                boost::optional<std::string> itemName = boost::none);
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
            boost::optional<std::type_index> getItemType() const;
            boost::optional<boost::uuids::uuid> getItemUUID() const;
            boost::optional<std::string> getItemName() const;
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
            boost::optional<boost::uuids::uuid> itemUUID_;
            boost::optional<std::string> itemName_;
        };
    } // end namespace entity_view
} // end namespace mars