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
#include <QHBoxLayout>

namespace mars
{
    namespace entity_view
    {
        EntityViewWidget::EntityViewWidget(QWidget* parent, cfg_manager::CFGManagerInterface* cfg) : 
            main_gui::BaseWidget(parent, cfg, "EntityViewWidget"),
            tmp_(new QLabel(parent))
        {
            tmp_->setText("Hello world");
            QHBoxLayout* layout = new QHBoxLayout(parent);
            layout->addWidget(tmp_);
            setLayout(layout);
        }

    } // end namespace entity_view
} // end namespace mars