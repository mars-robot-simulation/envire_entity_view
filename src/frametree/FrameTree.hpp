/**
 * \file FrameTreeNode.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <iostream>
#include <boost/graph/breadth_first_search.hpp>

#include <envire_core/items/ItemBase.hpp> // FrameId
#include <envire_core/items/Frame.hpp>    // Frame

#include "FrameTreeNode.hpp"


namespace mars
{
    namespace entity_view
    {
        class FrameTree
        {
        public:
            FrameTree(const envire::core::FrameId& rootFrameId);
            ~FrameTree();

            // --- rule of five ---
            FrameTree(const FrameTree&) = delete;
            void operator=(const FrameTree&) = delete;
            FrameTree(FrameTree&&) = delete;
            void operator=(FrameTree&&) = delete;

            // --- getter ---
            const envire::core::FrameId& getRootFrameId() const;
            const int getNumberOfFrames() const;
            FrameTreeNode* getRootNode();

            // --- tree structuring ---
            void addEdge(const envire::core::FrameId& parentFrameId, const envire::core::FrameId& childFrameId);
        private:
            FrameTreeNode* root_;
            std::unordered_map<envire::core::FrameId, FrameTreeNode*> nodeLookup_;
        };

        struct FrameTreeBuilder : public boost::default_bfs_visitor
        {
            FrameTreeBuilder(FrameTree& outTree) : outTree_(outTree)
            {}

            template <typename Edge, typename Graph>
            void tree_edge(Edge e, const Graph& g)
            {
                const auto& source = boost::source(e, g);
                const auto& target = boost::target(e, g);
                outTree_.addEdge(boost::get(&envire::core::Frame::id, g, source), 
                    boost::get(&envire::core::Frame::id, g, target));
            }

        private:
            FrameTree& outTree_;
        };
    } // end namespace entity_view
} // end namespace mars