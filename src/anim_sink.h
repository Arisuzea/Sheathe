#pragma once

namespace anim_sink
{
    [[nodiscard]] bool is_in_air() noexcept;
    void               reset() noexcept;
    void               register_on_player();
}