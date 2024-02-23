/**
 * \file DataWidgetWrapper.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QWidget>
#include <QVBoxLayout>

#include <envire_core/graph/EnvireGraph.hpp>
#include <envire_core/items/Frame.hpp>
#include <mars_interfaces/sim/ControlCenter.h>

#include <mars/cfg_manager/CFGManagerInterface.h>
#include <mars/config_map_gui/DataWidget.h>
#include <envire_core/items/Transform.hpp>

#include <mars/utils/mathUtils.h>

#include "frametree/FrameTreeNode.hpp" // NodeType


namespace mars
{
    namespace entity_view
    {
        class DataWidgetWrapper : public QWidget
        {
            Q_OBJECT
        public:
            DataWidgetWrapper(QWidget* parent);
            virtual ~DataWidgetWrapper() = default;

            // --- rule of five ---
            DataWidgetWrapper(const DataWidgetWrapper&) = delete;
            void operator=(const DataWidgetWrapper&) = delete;
            DataWidgetWrapper(DataWidgetWrapper&&) = delete;
            void operator=(DataWidgetWrapper&&) = delete;
        private:
            void setupForTransform(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId);

            std::shared_ptr<const envire::core::EnvireGraph> envireGraph_;
            mars::config_map_gui::DataWidget* dataWidget_;
        private slots:
            void slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType);
        };
    } // end namespace entity_view
} // end namespace mars