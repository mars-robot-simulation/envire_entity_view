/**
 * \file EntityViewWidget.cpp
 * \author Julian Liersch
 *
 */

/* Conventions:
 *   - the includes should be defined in the header file
 *   - atomic variables should use snake_case
 *   - instances of classes should use camelCase
 *   - method names are camelCase
 *   - always use braces
 *   - braces start in new line
 *   - indent with four tabs
 */
#include "EntityViewWidget.hpp"

#include <QModelIndex>

// to be removed
#include <QSplitter>
#include <QVBoxLayout>

namespace mars
{    namespace entity_view
    {
        EntityViewWidget::EntityViewWidget(
            QWidget* parent, 
            cfg_manager::CFGManagerInterface* cfg, 
            mars::interfaces::ControlCenter* controlCenter) 
            : mars::main_gui::BaseWidget(parent, cfg, "EntityViewWidget"),
            controlCenter_(controlCenter),
            frameTreeWidget_(new FrameTreeWidget{this}),
            dataWidgetWrapper_(new DataWidgetWrapper{this, controlCenter})
        {
            QObject::connect(
                frameTreeWidget_, SIGNAL(signalSelectedItem(
                    QString, QString, NodeType, boost::optional<std::type_index>, 
                    boost::optional<boost::uuids::uuid>, boost::optional<std::string>)), 
                dataWidgetWrapper_, SLOT(slotSelectedItem(
                    QString, QString, NodeType, boost::optional<std::type_index>, 
                    boost::optional<boost::uuids::uuid>, boost::optional<std::string>)));

            QSplitter* splitter = new QSplitter(this);
            splitter->addWidget(frameTreeWidget_);
            splitter->addWidget(dataWidgetWrapper_);
            
            QVBoxLayout* layout = new QVBoxLayout(this);
            layout->addWidget(splitter);
            setLayout(layout);
        }
    } // end namespace entity_view
} // end namespace mars