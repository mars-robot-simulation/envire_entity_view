/**
 * \file EntityView.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */

#pragma once
#include <lib_manager/LibInterface.hpp>
#include <lib_manager/LibManager.hpp>
#include <mars/main_gui/GuiInterface.h>

namespace mars
{
    namespace entity_view
    {
        class EntityView : public lib_manager::LibInterface
        {
        public:
            EntityView(lib_manager::LibManager* theManager);
            virtual ~EntityView();

            // --- LibInterface ---
            int getLibVersion() const override {return 1;}
            const std::string getLibName() const override {return std::string("entity_view");}

            CREATE_MODULE_INFO();

        private:
            main_gui::GuiInterface* mainGui_;

            void setupGUI();
        };

    } // end namespace entity_view
} // end namepsace mars