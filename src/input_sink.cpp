#include "pch.h"
#include "input_sink.h"
#include "sheathe_timer.h"

namespace input_sink
{
    namespace
    {
        class sink final : public RE::BSTEventSink<RE::InputEvent*>
        {
        public:
            static sink* get_singleton()
            {
                static sink instance;
                return &instance;
            }

            RE::BSEventNotifyControl ProcessEvent(
                RE::InputEvent* const*               a_events,
                RE::BSTEventSource<RE::InputEvent*>* /*a_source*/) override
            {
                if (!a_events || !*a_events)
                    return RE::BSEventNotifyControl::kContinue;

                for (auto* ev = *a_events; ev; ev = ev->next) {
                    if (ev->GetEventType() != RE::INPUT_EVENT_TYPE::kButton)
                        continue;

                    auto* button = ev->AsButtonEvent();
                    if (!button || !button->IsPressed())
                        continue;

                    const auto& user_event = button->QUserEvent();
                    if (user_event == "Left Attack/Block" ||
                        user_event == "Right Attack/Block") {
                        sheathe_timer::notify_input();
                        break;
                    }
                }

                return RE::BSEventNotifyControl::kContinue;
            }

        private:
            sink() = default;
        };
    }

    void register_listener()
    {
        auto* mgr = RE::BSInputDeviceManager::GetSingleton();
        if (!mgr) {
            logger::error("input_sink: BSInputDeviceManager null — skipping");
            return;
        }

        mgr->AddEventSink(sink::get_singleton());
        logger::info("input_sink: registered on BSInputDeviceManager");
    }
}