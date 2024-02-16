/**
 * \file FrameTreeNode.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QVector>

#include <envire_core/items/ItemBase.hpp>


namespace mars
{
    namespace entity_view
    {
        class FrameTreeNode
        {
        public:
            FrameTreeNode(const envire::core::FrameId& frameId, FrameTreeNode* parent=nullptr);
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

            // --- data ---
            const envire::core::FrameId& getFrameId() const;
        private:
            const envire::core::FrameId frameId_;
            FrameTreeNode* parent_;
            QVector<FrameTreeNode*> children_;
        };
    } // end namespace entity_view
} // end namespace mars