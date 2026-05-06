#include "pch.h"
#include "menu_listener.h"
#include "sheathe_timer.h"
#include "anim_sink.h"
#include "settings.h"

namespace menu_listener
{
    namespace
    {
        // Counter-based nesting guard.
        // Skyrim can have overlapping menu open/close events
        // (e.g. FavoritesMenu opens over InventoryMenu).
        // Only pause on 0→1 and resume on 1→0.
        static std::atomic<int> s_open_count{ 0 };

        void on_menu_open(const RE::BSFixedString& a_menu_name)
        {
            const int prev = s_open_count.fetch_add(1, std::memory_order_relaxed);
            if (prev == 0)
                sheathe_timer::pause();

            // Dialogue sheathe — fires regardless of nesting level.
            if (!settings::sheathe_on_dialogue)
                return;
            if (a_menu_name != "Dialogue Menu")
                return;
            if (anim_sink::is_in_air())
                return;

            auto* player = RE::PlayerCharacter::GetSingleton();
            if (!player)
                return;

            auto* actor = static_cast<RE::Actor*>(player);
            if (actor->AsActorState()->GetWeaponState() == RE::WEAPON_STATE::kDrawn)
                actor->DrawWeaponMagicHands(false);
        }

        void on_menu_close()
        {
            const int prev = s_open_count.fetch_sub(1, std::memory_order_relaxed);
            if (prev <= 1) {
                // Clamp — guard against mismatched open/close
                // events on load/reload.
                s_open_count.store(0, std::memory_order_relaxed);
                sheathe_timer::resume();
            }
        }

        class sink final : public RE::BSTEventSink<RE::MenuOpenCloseEvent>
        {
        public:
            static sink* get_singleton()
            {
                static sink instance;
                return &instance;
            }

            RE::BSEventNotifyControl ProcessEvent(
                const RE::MenuOpenCloseEvent*               a_event,
                RE::BSTEventSource<RE::MenuOpenCloseEvent>* /*a_source*/) override
            {
                if (!a_event)
                    return RE::BSEventNotifyControl::kContinue;

                if (a_event->opening)
                    on_menu_open(a_event->menuName);
                else
                    on_menu_close();

                return RE::BSEventNotifyControl::kContinue;
            }

        private:
            sink() = default;
        };
    }

    void register_listener()
    {
        auto* ui = RE::UI::GetSingleton();
        if (!ui) {
            logger::error("menu_listener: RE::UI null — skipping");
            return;
        }

        ui->AddEventSink<RE::MenuOpenCloseEvent>(sink::get_singleton());
        logger::info("menu_listener: registered on RE::UI for MenuOpenCloseEvent");
    }
}