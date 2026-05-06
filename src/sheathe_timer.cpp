#include "pch.h"
#include "sheathe_timer.h"
#include "anim_sink.h"
#include "settings.h"

#include <chrono>

namespace sheathe_timer
{
    using clock_t = std::chrono::steady_clock;

    static clock_t::time_point s_idle_since{};
    static clock_t::time_point s_pause_start{};
    static bool                s_tracking{ false };
    static bool                s_paused{ false };

    static void do_tick()
    {
        if (!settings::sheathe_on_timer || s_paused)
            return;

        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player)
            return;

        auto* actor = static_cast<RE::Actor*>(player);

        const bool drawn     = actor->AsActorState()->GetWeaponState() ==
                               RE::WEAPON_STATE::kDrawn;
        const bool in_combat = actor->IsInCombat();
        const bool in_air    = anim_sink::is_in_air();

        if (!drawn || in_combat || in_air) {
            // Conditions broken — drop tracking but preserve
            // s_idle_since so notify_input() remains meaningful.
            s_tracking = false;
            return;
        }

        if (!s_tracking) {
            // Weapon just drawn — start the idle clock.
            s_idle_since = clock_t::now();
            s_tracking   = true;
            return;
        }

        const float elapsed =
            std::chrono::duration<float>(clock_t::now() - s_idle_since)
                .count();

        if (elapsed >= settings::sheathe_delay) {
            actor->DrawWeaponMagicHands(false);
            s_tracking = false;
        }
    }

    static void tick()
    {
        do_tick();
        SKSE::GetTaskInterface()->AddTask(tick);
    }

    // Called by input_sink on attack input.
    // Resets the idle clock — does not touch s_tracking,
    // tick() owns all tracking state transitions.
    void notify_input()
    {
        s_idle_since = clock_t::now();
    }

    // Called by menu_listener on any menu open.
    void pause()
    {
        if (s_paused)
            return;
        s_pause_start = clock_t::now();
        s_paused      = true;
    }

    // Called by menu_listener on any menu close.
    // Extends s_idle_since by the time spent in menu so the
    // inactivity countdown doesn't advance while menus are open.
    void resume()
    {
        if (!s_paused)
            return;

        if (s_tracking)
            s_idle_since += clock_t::now() - s_pause_start;

        s_paused = false;
    }

    // Called on kPostLoadGame — wipe all transient state.
    void reset()
    {
        s_tracking    = false;
        s_paused      = false;
        s_idle_since  = clock_t::now();
        s_pause_start = clock_t::now();
    }

    void start()
    {
        reset();
        SKSE::GetTaskInterface()->AddTask(tick);
        logger::info("sheathe_timer: started");
    }
}