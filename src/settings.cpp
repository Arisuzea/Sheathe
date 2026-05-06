#include "pch.h"
#include "settings.h"

#include "SimpleIni.h"

namespace settings
{
    void load()
    {
        CSimpleIniA ini;
        ini.SetUnicode();

        const auto path =
            std::filesystem::current_path() /
            "Data/SKSE/Plugins/Sheathe.ini";

        if (ini.LoadFile(path.string().c_str()) < 0) {
            logger::warn(
                "settings: Sheathe.ini not found — using defaults");
            return;
        }

        sheathe_delay = static_cast<float>(
            ini.GetDoubleValue("General", "sheathe_delay",
                static_cast<double>(sheathe_delay)));

        sheathe_on_dialogue =
            ini.GetBoolValue("General", "sheathe_on_dialogue",
                sheathe_on_dialogue);

        sheathe_on_timer =
            ini.GetBoolValue("General", "sheathe_on_timer",
                sheathe_on_timer);

        logger::info(
            "settings: loaded — delay={:.1f}s dialogue={} timer={}",
            sheathe_delay,
            sheathe_on_dialogue,
            sheathe_on_timer);
    }
}