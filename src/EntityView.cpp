/**
 * \file EntityView.cpp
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
#include "EntityView.hpp"
#include <mars_interfaces/Logging.hpp>


namespace mars
{
    namespace entity_view
    {
        EntityView::EntityView(lib_manager::LibManager* theManager) :
            lib_manager::LibInterface(theManager),
            mainGui_(nullptr)
        {
            setupGUI();
        }

        EntityView::~EntityView()
        {}

        void EntityView::setupGUI()
        {
            mainGui_ = libManager->getLibraryAs<main_gui::GuiInterface>(std::string("main_gui"));
            //mainGui_->addGenericMenuAction("Plugins/EntityView", 0, nullptr);
        }

    } // end namespace entity_view
} // end namespace mars

DESTROY_LIB(mars::entity_view::EntityView);
CREATE_LIB(mars::entity_view::EntityView);
