/**
 * \file EntityViewWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <mars/main_gui/BaseWidget.h>
#include <mars/cfg_manager/CFGManagerInterface.h>
#include <mars_interfaces/Logging.hpp>
#include <QLabel>

#include "frametree/FrameTreeModel.hpp"
#include "frametree/FrameTreeView.hpp"


namespace mars
{
    namespace entity_view
    {
        class EntityViewWidget : public mars::main_gui::BaseWidget
        {
            Q_OBJECT
        public:
            EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg);
            virtual ~EntityViewWidget();

            // --- rule of five ---
            EntityViewWidget(const EntityViewWidget&) = delete;
            void operator=(const EntityViewWidget&) = delete;
            EntityViewWidget(EntityViewWidget&&) = delete;
            void operator=(EntityViewWidget&&) = delete;
        private:
            FrameTreeView* frameTreeView_;
            FrameTreeModel* frameTreeModel_;

            QLabel* tmp_;

        private slots:
            void slotFrameTreeViewSelectionChanged(const QString& tmp);
        };
    } // end namespace entity_view
} // end namespace mars