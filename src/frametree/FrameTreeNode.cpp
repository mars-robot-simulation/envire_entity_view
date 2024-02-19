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
        FrameTreeNode::FrameTreeNode(const envire::core::FrameId& frameId) :
            frameId_(envire::core::FrameId{frameId}),
            parent_(nullptr)
        {}

        FrameTreeNode::~FrameTreeNode()
        {
            for(auto child: children_)
            {
                if(child)
                {
                    delete child;
                }
            }
        }

        void FrameTreeNode::appendChild(FrameTreeNode* child)
        {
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

        const envire::core::FrameId& FrameTreeNode::getFrameId() const
        {
            return frameId_;
        }

        bool FrameTreeNode::isRoot() const
        {
            return parent_ == nullptr;
        }
    } // end namespace entity_view
} // end namespace mars