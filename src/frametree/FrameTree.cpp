/**
 * \file FrameTree.cpp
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
            envireGraph_(std::const_pointer_cast<const envire::core::EnvireGraph>(mars::interfaces::ControlCenter::envireGraph)),
            root_(new FrameTreeNode{rootFrameId, *envireGraph_, NodeType::kFrameNode})
        {
            nodeLookup_[rootFrameId] = root_;

            // build from enviregraph
            auto envireRoot = envireGraph_->vertex(getRootFrameId());
            envireGraph_->breadthFirstSearch(envireRoot, boost::visitor(FrameTreeBuilder(*this)));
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

        const int FrameTree::getNumberOfFrames() const
        {
            return nodeLookup_.size();
        }

        void FrameTree::addEdge(
            const envire::core::FrameId& parentFrameId, 
            const envire::core::FrameId& childFrameId)
        {
            FrameTreeNode* const parent = nodeLookup_.at(parentFrameId);
            FrameTreeNode* const childNode = new FrameTreeNode{childFrameId, *envireGraph_, NodeType::kFrameNode};
            parent->appendChild(childNode);
            nodeLookup_[childFrameId] = childNode;
        }
    } // end namespace entity_view
} // end namespace mars