/**
 * \file EntityViewWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <mars/main_gui/BaseWidget.h>
#include <mars/cfg_manager/CFGManagerInterface.h>
#include <mars/config_map_gui/DataWidget.h>
#include <mars_interfaces/Logging.hpp>

#include "frametree/FrameTreeWidget.hpp"
#include "frametree/FrameTreeNode.hpp" // NodeType





namespace mars
{
    namespace entity_view
    {
        class EntityViewWidget : public mars::main_gui::BaseWidget
        {
            Q_OBJECT
        public:
            EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg);
            virtual ~EntityViewWidget() = default;

            // --- rule of five ---
            EntityViewWidget(const EntityViewWidget&) = delete;
            void operator=(const EntityViewWidget&) = delete;
            EntityViewWidget(EntityViewWidget&&) = delete;
            void operator=(EntityViewWidget&&) = delete;
        private:
            FrameTreeWidget* frameTreeWidget_;
            mars::config_map_gui::DataWidget* dataWidget_;

        private slots:
            void slotSelectedItem(const QString& frameId, NodeType nodeType);
        };
    } // end namespace entity_view
} // end namespace mars