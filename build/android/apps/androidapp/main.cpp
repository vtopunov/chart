#include <android/log.h>
#include <android_native_app_glue.h>

#include <cstddef>
#include <cstdint>


namespace
{
    constexpr auto debug_write = [] (const char* text) noexcept
    {        
        (void)__android_log_write(ANDROID_LOG_DEBUG, "org.chart", text);
    };

    int engine_init_display(android_app* engine) noexcept
    {
        debug_write("engine_init_display\n");
        return 0;
    }

    void engine_draw_frame(android_app* engine) noexcept
    {
        debug_write("engine_draw_frame\n");
    }

    void engine_term_display(android_app* engine) noexcept
    {
        debug_write("engine_term_display\n");
    }

    int32_t engine_handle_input(android_app* app, AInputEvent* event) noexcept
    {
        debug_write("engine_handle_input\n");
        return 0;
    }

    void engine_handle_cmd(android_app* app, int32_t cmd) noexcept
    {
        switch (cmd)
        {
        case APP_CMD_INIT_WINDOW:
            if (app->window)
            {
                engine_init_display(app);
                engine_draw_frame(app);
            }
            break;

        case APP_CMD_TERM_WINDOW:
            engine_term_display(app);
            break;

        case APP_CMD_LOST_FOCUS:
            engine_draw_frame(app);
            break;
        }
    }

    void app_main(android_app* state) noexcept
    {
        state->userData = state;
        state->onAppCmd = engine_handle_cmd;
        state->onInputEvent = engine_handle_input;

        {
            int events{ 0 };
            android_poll_source* source{ nullptr };

            for (;;)
            {
                if (const auto ident = ALooper_pollOnce(-1, nullptr, &events, (void**)&source); ident >= 0)
                {
                    if (source)
                    {
                        source->process(state, source);
                    }

                    if (state->destroyRequested)
                    {
                        engine_term_display(state);
                        return;
                    }
                }

                engine_draw_frame(state);
            };
        }
    }
}

extern "C" void android_main(android_app* state)
{    
    app_main(state);
}
