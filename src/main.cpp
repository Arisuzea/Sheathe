#include "pch.h"
#include "plugin.h"
#include "anim_sink.h"
#include "input_sink.h"
#include "menu_listener.h"
#include "settings.h"
#include "sheathe_timer.h"

namespace
{
    void setup_log()
    {
        auto path = logger::log_directory();
        if (!path)
            return;

        *path /= "Sheathe.log"sv;
        auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(
            path->string(), true);
        auto log = std::make_shared<spdlog::logger>("global"s,
            std::move(sink));
        log->set_level(spdlog::level::info);
        log->flush_on(spdlog::level::info);
        spdlog::set_default_logger(std::move(log));
    }

    void on_message(SKSE::MessagingInterface::Message* a_msg)
    {
        switch (a_msg->type) {

        case SKSE::MessagingInterface::kInputLoaded:
            menu_listener::register_listener();
            input_sink::register_listener();
            anim_sink::register_on_player();
            sheathe_timer::start();
            break;

        case SKSE::MessagingInterface::kPostLoadGame:
            anim_sink::register_on_player();
            anim_sink::reset();
            sheathe_timer::reset();
            logger::info("main: state reset after load");
            break;

        default:
            break;
        }
    }
}

SKSEPluginLoad(const SKSE::LoadInterface* a_skse)
{
    SKSE::Init(a_skse);
    setup_log();

    logger::info("{} loading", Plugin::NAME);

    settings::load();

    auto* messaging = SKSE::GetMessagingInterface();
    if (!messaging || !messaging->RegisterListener(on_message)) {
        logger::error("main.cpp: failed to register messaging listener");
        return false;
    }

    return true;
}