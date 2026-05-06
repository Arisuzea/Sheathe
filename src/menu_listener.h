#pragma once

#include "RE/Skyrim.h"

namespace menu_listener
{
    class dialogue_sheathe_sink final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
    {
    public:
        RE::BSEventNotifyControl ProcessEvent(
            const RE::MenuOpenCloseEvent*               a_event,
            RE::BSTEventSource<RE::MenuOpenCloseEvent>* a_source) override;

        static dialogue_sheathe_sink* get_singleton();
    };

    void register_listener();
}