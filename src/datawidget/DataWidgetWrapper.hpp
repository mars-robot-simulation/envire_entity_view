/**
 * \file DataWidgetWrapper.hpp
 * \author Julian Liersch
 * \brief todo
 *
 */
#pragma once

#include <QWidget>
#include <QVBoxLayout>

#include <mars/config_map_gui/DataWidget.h>
#include <mars/cfg_manager/CFGManagerInterface.h>

#include <envire_core/graph/EnvireGraph.hpp>
#include <envire_core/items/Item.hpp>
#include <envire_core/items/Frame.hpp>
#include <envire_core/items/Transform.hpp>

#include <mars_interfaces/core_objects_exchange.h>
#include <mars_interfaces/sim/AbsolutePose.hpp>
#include <mars_interfaces/sim/PhysicsInterface.h>
#include <mars_interfaces/sim/ControlCenter.h>
#include <mars_interfaces/sim/DynamicObject.hpp>

#include <mars_utils/mathUtils.h>
#include <mars_utils/misc.h>
#include <configmaps/ConfigData.h>

#include "frametree/FrameTreeNode.hpp" // NodeType
#include "ConfigItemHelper.hpp"


namespace mars
{
    namespace entity_view
    {
        namespace constants
        {
            extern const char* kLocalCoordinateGroupName;
            extern const char* kGlobalCoordinateGroupName;
            extern const char* kLocalPositionName;
            extern const char* kGlobalPositionName;
        } // end namespace constants

        class DataWidgetWrapper : public QWidget
        {
            Q_OBJECT
        public:
            DataWidgetWrapper(QWidget* parent, mars::interfaces::ControlCenter* controlCenter);
            virtual ~DataWidgetWrapper() = default;

            // --- rule of five ---
            DataWidgetWrapper(const DataWidgetWrapper&) = delete;
            void operator=(const DataWidgetWrapper&) = delete;
            DataWidgetWrapper(DataWidgetWrapper&&) = delete;
            void operator=(DataWidgetWrapper&&) = delete;
        private:
            mars::interfaces::AbsolutePose* getAbsolutePose(const envire::core::FrameId& frameId);
            envire::core::FrameId getFrameId(std::shared_ptr<mars::interfaces::DynamicObject> dynamicObject) const;
            envire::core::FrameId getParentFrameId(const envire::core::FrameId& frameId) const;
            std::shared_ptr<mars::interfaces::SubControlCenter> getSubControlCenter(const envire::core::FrameId& frameId);
            

            void setupDataWidgetForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId);
            configmaps::ConfigMap setupConfigMapForFrame(const envire::core::FrameId& childFrameId, const envire::core::FrameId& parentFrameId);
            void modifyForFrame(const std::string& name, const std::string& value);
            void handleCoordinateModification(const std::string& name, const std::string& value, configmaps::ConfigMap& configMap);
            bool propagateTransformation(const envire::core::FrameId& origin, const envire::core::FrameId& target, const envire::core::Transform& newTransform, bool localCoordinatesChanged = false, bool rotate = false);

            std::shared_ptr<envire::core::EnvireGraph> envireGraph_;
            mars::interfaces::ControlCenter* controlCenter_;
            mars::config_map_gui::DataWidget* dataWidget_;
            boost::optional<NodeType> currentNodeType_;
            boost::optional<std::string> currentNodeName_;
        private slots:
            void slotSelectedItem(QString frameId, QString parentFrameId, NodeType nodeType);
            // @slotValueChanged: Will be triggered when DataWidget::valueChanged(std::string, std::string) is emitted
            void slotValueChanged(std::string name, std::string value);

            void slotRefreshValues();
        };

        struct FrameLocator : public boost::default_bfs_visitor
        {
            FrameLocator(const std::shared_ptr<const mars::interfaces::DynamicObject> dynamicObject, envire::core::FrameId& outFrameId) :
                outFrameId_{outFrameId}, dynamicObject_{dynamicObject}
            {}

            template <typename Vertex, typename Graph>
            void discover_vertex(Vertex v, const Graph& g)
            {
                envire::core::Frame::ItemMap items{boost::get(&envire::core::Frame::items, g, v)};
                const auto& it = items.find(std::type_index{typeid(envire::core::Item<mars::interfaces::DynamicObjectItem>)});
                if (it != items.end())
                {
                    for (const auto& item : it->second)
                    {
                        std::shared_ptr<mars::interfaces::DynamicObject> currentObject = reinterpret_cast<mars::interfaces::DynamicObjectItem*>(item->getRawData())->dynamicObject;
                        if (currentObject.get() == dynamicObject_.get())
                        {
                            outFrameId_ = boost::get(&envire::core::Frame::id, g, v);
                        }
                    }
                }
            }
        private:
            envire::core::FrameId& outFrameId_;
            const std::shared_ptr<const mars::interfaces::DynamicObject> dynamicObject_;
        };

        struct ParentFrameLocator : public boost::default_bfs_visitor
        {
            ParentFrameLocator(const envire::core::FrameId& frameId, envire::core::FrameId& outFrameId) :
                outFrameId_{outFrameId}, frameId_{frameId}
            {}

            template <typename Edge, typename Graph>
            void tree_edge(Edge e, const Graph& g)
            {
                const auto& sourceFrame = boost::source(e, g);
                const auto& targetFrame = boost::target(e, g);
                const envire::core::FrameId& sourceFrameId = boost::get(&envire::core::Frame::id, g, sourceFrame);
                const envire::core::FrameId& targetFrameId = boost::get(&envire::core::Frame::id, g, targetFrame);
                if (targetFrameId == frameId_)
                {
                    outFrameId_ = sourceFrameId;
                }
            }
        private:
            envire::core::FrameId& outFrameId_;
            const envire::core::FrameId& frameId_;
        };
    } // end namespace entity_view
} // end namespace mars