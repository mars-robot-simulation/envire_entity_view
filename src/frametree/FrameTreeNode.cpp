/**
 * \file FrameTreeNode.cpp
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
#include "FrameTreeNode.hpp"

#include <iostream>


namespace mars
{
    namespace entity_view
    {
        FrameTreeNode::FrameTreeNode(
                const envire::core::FrameId& frameId, 
                const envire::core::EnvireGraph& envireGraph, 
                NodeType nodeType,
                boost::optional<std::type_index> itemType,
                boost::optional<boost::uuids::uuid> itemUuid) :
            nodeType_(nodeType),
            frameId_(frameId),
            parent_(nullptr),
            transformationNode_(nullptr),
            childrenGroupNode_(nullptr),
            itemGroupNode_(nullptr),
            itemType_(itemType),
            itemUuid_(itemUuid)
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
                assert(itemUuid_.has_value());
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
                case NodeType::kTransformationNode:
                    name = std::string{"transformation"};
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
                        name = std::string(itemType_->name()).substr(21);
                    }
                    name += " (" + std::to_string(childrenCount()) + ")";
                    break;
                case NodeType::kItemNode:
                    // TODO: Prettier name
                    name = boost::uuids::to_string(*itemUuid_);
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

        void FrameTreeNode::addFrameSubNodes(const envire::core::FrameId& frameId, const envire::core::EnvireGraph& envireGraph)
        {
            transformationNode_ = new FrameTreeNode{frameId, envireGraph, NodeType::kTransformationNode};
            appendChild(transformationNode_);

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
                // Add group node for type
                FrameTreeNode* itemTypeGroupNode = 
                    new FrameTreeNode{frameId_, envireGraph, NodeType::kItemTypeGroupNode, itemType};
                itemGroupNode_->appendChild(itemTypeGroupNode);

                // Add items for current type as children of new item type group node
                const envire::core::Frame::ItemList& items = envireGraph.getItems(frameId_, itemType);
                for (const auto& item : items)
                {
                    itemTypeGroupNode->appendChild(
                        new FrameTreeNode{frameId_, envireGraph, NodeType::kItemNode, itemType, item->getID()});
                }
            }
        }
    } // end namespace entity_view
} // end namespace mars