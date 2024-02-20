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


namespace mars
{
    namespace entity_view
    {
        FrameTreeNode::FrameTreeNode(const envire::core::FrameId& frameId, NodeType nodeType) :
            nodeType_(nodeType),
            frameId_(frameId),
            parent_(nullptr),
            transformationNode_(nullptr),
            childrenGroupNode_(nullptr),
            itemGroupNode_(nullptr)
        {
            if (nodeType == NodeType::kFrameNode)
            {
                addFrameSubNodes(frameId);
                addItemNodes();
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
                default:
                    throw std::logic_error("Not implemented yet");
            }

            return QString::fromStdString(name);
        }

        const envire::core::FrameId& FrameTreeNode::getFrameId() const
        {
            return frameId_;
        }

        NodeType FrameTreeNode::getNodeType() const
        {
            return nodeType_;
        }

        bool FrameTreeNode::isFrame() const
        {
            return getNodeType() == NodeType::kFrameNode;
        }

        void FrameTreeNode::addFrameSubNodes(const envire::core::FrameId& frameId)
        {
            transformationNode_ = new FrameTreeNode{frameId, NodeType::kTransformationNode};
            appendChild(transformationNode_);

            itemGroupNode_ = new FrameTreeNode{frameId, NodeType::kItemGroupNode};
            appendChild(itemGroupNode_);

            childrenGroupNode_ = new FrameTreeNode{frameId, NodeType::kChildrenGroupNode};
            appendChild(childrenGroupNode_);
        }

        void FrameTreeNode::addItemNodes()
        {
            // TODO
        }
    } // end namespace entity_view
} // end namespace mars