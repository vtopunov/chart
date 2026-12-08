#include "event_loop.h"

#include <os/os.h>

#include <ui/window.h>
#include <ui/event_processors_storage.h>


namespace ui
{
    namespace private_detail_event_loop
    {
        void message_wait_for(const milliseconds timeout) noexcept
        {
            static_assert(sizeof(milliseconds::rep) > sizeof(dword_t));
            static_assert(std::is_same_v<decltype(timeout), decltype(infinite)>);
            static_assert(numeric_max_v<dword_t> == infinite.count());
            static_assert(numeric_max_v<dword_t> == INFINITE);

            MsgWaitForMultipleObjectsEx
            (
                0u,
                nullptr,
                clamp_cast<dword_t>(to_unsigned(timeout.count())),
                QS_ALLEVENTS,
                MWMO_ALERTABLE
            );
        }

        void process_message(const os::message_t* msg) noexcept
        {
            static_assert(msg_storage_size <= sizeof(MSG));
            static_assert(msg_storage_align <= alignof(MSG));
            static_assert(pm_remove == PM_REMOVE);

            TranslateMessage(msg);
            DispatchMessageW(msg);
        }
        
        event_style e_style(const os::message_t* msg) noexcept
        {
            return underlying_cast<event_style>(msg->message);
        }

        word_parameter_t word_parameter(const os::message_t* msg) noexcept
        {
            return msg->wParam;
        }
        
        void sizes_initialization() noexcept
        {
            constexpr auto make_size_event = [] (window_handle_t w, pxsizes sizes) noexcept
            {
                return size_event{ w, event_style::size, 0u, MAKELPARAM(sizes.width(), sizes.height()) };
            };

            for (const auto& window_dep : roots())
            {
                const auto window = window_dep.current;
                const auto size_e = make_size_event(window, ui::sizes(window));

                for (const auto& processor : event_processors_global().lock())
                {
                    if (window == processor.window && processor(size_e))
                    {
                        break;
                    }
                }
            }
        }
    }
}