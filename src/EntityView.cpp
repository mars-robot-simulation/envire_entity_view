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

namespace mars
{
    namespace entity_view
    {


        EntityView::EntityView(lib_manager::LibManager* theManager) :
            lib_manager::LibInterface(theManager)
        {
            std::cout << "init entity view" << std::endl;
            setupGUI();
        }

        EntityView::~EntityView()
        {
        }

        void EntityView::menuAction(int action, bool checked)
        {
            // window not created -> create
            LOG_INFO("Entry clicked");
            // window open -> top front
        }

        void EntityView::setupGUI()
        {
            main_gui::GuiInterface* mainGui_ = 
                libManager->getLibraryAs<main_gui::GuiInterface>(std::string("main_gui"));
            mainGui_->addGenericMenuAction("Plugins/EntityView", 0, this);
        }

    } // end namespace entity_view
} // end namespace mars

DESTROY_LIB(mars::entity_view::EntityView);
CREATE_LIB(mars::entity_view::EntityView);
