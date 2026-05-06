#include "pch.h"
#include "anim_sink.h"

namespace anim_sink
{
    namespace
    {
        std::atomic<bool> s_in_air{ false };

        class sink final : public RE::BSTEventSink<RE::BSAnimationGraphEvent>
        {
        public:
            static sink* get_singleton()
            {
                static sink instance;
                return &instance;
            }

            RE::BSEventNotifyControl ProcessEvent(
                const RE::BSAnimationGraphEvent*               a_event,
                RE::BSTEventSource<RE::BSAnimationGraphEvent>* /*a_source*/) override
            {
                if (!a_event)
                    return RE::BSEventNotifyControl::kContinue;

                const auto& tag = a_event->tag;

                if (tag == "JumpDown") {
                    s_in_air.store(true, std::memory_order_relaxed);
                } else if (tag == "JumpLandSoft" || tag == "JumpLandFailSafe") {
                    s_in_air.store(false, std::memory_order_relaxed);
                }

                return RE::BSEventNotifyControl::kContinue;
            }

        private:
            sink() = default;
        };
    }

    bool is_in_air() noexcept
    {
        return s_in_air.load(std::memory_order_relaxed);
    }

    void reset() noexcept
    {
        s_in_air.store(false, std::memory_order_relaxed);
    }

    void register_on_player()
    {
        auto* player = RE::PlayerCharacter::GetSingleton();
        if (!player) {
            logger::error("anim_sink: PlayerCharacter singleton null — skipping");
            return;
        }

        static_cast<RE::Actor*>(player)
            ->AddAnimationGraphEventSink(sink::get_singleton());

        logger::info("anim_sink: registered on player");
    }
}