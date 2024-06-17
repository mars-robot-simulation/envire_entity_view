/**
 * \file FrameTreeWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QWidget>
#include <QVBoxLayout>

#include "FrameTreeModel.hpp"
#include "FrameTreeView.hpp"

// Update button as temporary solution to keep up to date with current envire graph
#include <QPushButton>


namespace mars
{
    namespace entity_view
    {
        class FrameTreeWidget : public QWidget
        {
            Q_OBJECT
        public:
            FrameTreeWidget(QWidget* parent);
            virtual ~FrameTreeWidget() = default;

            // --- rule of five ---
            FrameTreeWidget(const FrameTreeWidget&) = delete;
            void operator=(const FrameTreeWidget&) = delete;
            FrameTreeWidget(FrameTreeWidget&&) = delete;
            void operator=(FrameTreeWidget&&) = delete;

            void reset();
        private:
            FrameTreeView* frameTreeView_;
            FrameTreeModel* frameTreeModel_;

            QPushButton* updateViewButton_;

        signals:
            void signalSelectedItem(
                QString frameId, QString parentFrameId, NodeType nodeType, boost::optional<std::type_index> itemType,
                boost::optional<boost::uuids::uuid> itemUUID, boost::optional<std::string> itemName);

        private slots:
            void slotSelectedItem(
                QString frameId, QString parentFrameId, NodeType nodeType, boost::optional<std::type_index> itemType,
                boost::optional<boost::uuids::uuid> itemUUID, boost::optional<std::string> itemName);
        };
    } // end namespace entity_view
} // end namespace mars