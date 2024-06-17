/**
 * \file EntityViewWidget.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once


#include <main_gui/BaseWidget.h>
#include <cfg_manager/CFGManagerInterface.h>
#include <mars_interfaces/Logging.hpp>

#include "frametree/FrameTreeWidget.hpp"
#include "frametree/FrameTreeNode.hpp" // NodeType
#include "datawidget/DataWidgetWrapper.hpp"


namespace mars
{
    namespace entity_view
    {
        class EntityViewWidget : public mars::main_gui::BaseWidget
        {
            Q_OBJECT
        public:
            EntityViewWidget(
                QWidget* parent, 
                cfg_manager::CFGManagerInterface* cfg, 
                mars::interfaces::ControlCenter* controlCenter);
            virtual ~EntityViewWidget() = default;

            // --- rule of five ---
            EntityViewWidget(const EntityViewWidget&) = delete;
            void operator=(const EntityViewWidget&) = delete;
            EntityViewWidget(EntityViewWidget&&) = delete;
            void operator=(EntityViewWidget&&) = delete;

            void reset();
        private:
            std::shared_ptr<const envire::core::EnvireGraph> envireGraph_;
            mars::interfaces::ControlCenter* controlCenter_;
            FrameTreeWidget* frameTreeWidget_;
            DataWidgetWrapper* dataWidgetWrapper_;
        };
    } // end namespace entity_view
} // end namespace mars