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
#include "FrameTree.hpp"


namespace mars
{
    namespace entity_view
    {
        FrameTree::FrameTree(const envire::core::FrameId& rootFrameId) :
            root_(new FrameTreeNode{rootFrameId})
        {
            nodeLookup_[rootFrameId] = root_;
        }

        FrameTree::~FrameTree()
        {
            if(root_)
            {
                delete root_;
            }
        }

        FrameTreeNode* FrameTree::getRootNode()
        {
            return root_;
        }

        const envire::core::FrameId& FrameTree::getRootFrameId() const
        {
            return root_->getFrameId();
        }

        const int FrameTree::getNumberOfNodes() const
        {
            return root_->childrenCount();
        }

        void FrameTree::addEdge(const envire::core::FrameId& parentFrameId, const envire::core::FrameId& childFrameId)
        {
            // Search parent TODO
            auto& parent = nodeLookup_.at(parentFrameId);

            // Append child to parent
            FrameTreeNode* childNode = new FrameTreeNode(childFrameId);
            parent->appendChild(childNode);
            nodeLookup_[childFrameId] = childNode;
        }
    } // end namespace entity_view
} // end namespace marsGraph parsen