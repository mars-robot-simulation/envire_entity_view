/**
 * \file EntityViewWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QTreeView>

#include <mars/main_gui/BaseWidget.h>
#include <mars/cfg_manager/CFGManagerInterface.h>
#include <mars_interfaces/sim/ControlCenter.h>
#include <envire_core/graph/TreeView.hpp>
#include <mars_interfaces/Logging.hpp>

#include "model/FrameTreeModel.hpp"


namespace mars
{
    namespace entity_view
    {
        class EntityViewWidget : public mars::main_gui::BaseWidget
        {
        public:
            EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg);
            virtual ~EntityViewWidget() = default;

            // --- rule of five ---
            EntityViewWidget(const EntityViewWidget&) = delete;
            void operator=(const EntityViewWidget&) = delete;
            EntityViewWidget(EntityViewWidget&&) = delete;
            void operator=(EntityViewWidget&&) = delete;
        private:
            QTreeView* frameTreeView_;
            FrameTreeModel* frameTreeModel_;
        };
    } // end namespace entity_view
} // end namespace mars