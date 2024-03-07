/**
 * \file FrameTreeView.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QTreeView>

#include "FrameTreeNode.hpp" // NodeType


namespace mars
{
    namespace entity_view
    {
        class FrameTreeView : public QTreeView
        {
            Q_OBJECT
        public:
            FrameTreeView(QWidget* parent = nullptr);
            ~FrameTreeView() = default;

            // --- rule of five ---
            FrameTreeView(const FrameTreeView&) = delete;
            void operator=(const FrameTreeView&) = delete;
            FrameTreeView(FrameTreeView&&) = delete;
            void operator=(FrameTreeView&&) = delete;

            // --- QTreeView overrides ---
            void setModel(QAbstractItemModel* model);

        signals:
            void signalSelectedItem(
                const QString& frameId, const QString& parentFrameId, NodeType nodeType, 
                boost::optional<std::type_index> itemType, boost::optional<boost::uuids::uuid> itemUUID,
                boost::optional<std::string> itemName);

        private slots:
            void emitSelectedItem();
        };
    } // end namespace entity_view
} // end namespace mars