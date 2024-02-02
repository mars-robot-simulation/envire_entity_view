/**
 * \file FrameTreeNode.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QVector>


namespace mars
{
    namespace entity_view
    {
        class FrameTreeNode
        {
        public:
            FrameTreeNode(FrameTreeNode* parent=nullptr);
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

            // --- data ---
            // TODO
        private:
            QVector<FrameTreeNode*> children_;
            FrameTreeNode* parent_;
        };
    } // end namespace entity_view
} // end namespace mars