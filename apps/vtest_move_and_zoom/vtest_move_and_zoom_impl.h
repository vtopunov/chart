#pragma once


namespace vtest_move_and_zoom
{
    using figure_area = rectangle<pxoff_t>;

    template<class T>
    [[nodiscard]] constexpr bool apply_zoom(figure_area& rc, T&& zoom) noexcept
    {
        using vec2i_t = vec2<intmax_t>;  

        const auto vzoom = md_ceil_cast<vec2i_t>(std::forward<T>(zoom));
        const auto [vposition, vsizes] = md_numeric_cast<vec2<vec2i_t>>(rc.position, rc.sizes);

        const figure_area new_rc
        { 
            .position{ md_clamp_cast<pxoffs>(vposition - vzoom / 2) },
            .sizes{ md_clamp_cast<pxsizes>(vsizes + vzoom) }
        };

        return px::update_pxf(rc, new_rc);
    }

    [[nodiscard]]
    inline bool apply_nzoom(figure_area& rc, double rot) noexcept
    {
        constexpr auto mul = 0.05;
        const auto sign = 1 - 2 * std::signbit(rot);
        const auto step_mul = sign * pow(mul, abs(rot));
        return apply_zoom(rc, rc.sizes * step_mul);
    }

    [[nodiscard]]
    constexpr figure_area default_area(pxsizes viewport) noexcept
    {
        return
        {
            .position{ md_narrow<pxoffs>(viewport / 4_npx) },
            .sizes{ viewport / 2_npx }
        };
    }

    class shaders_lib
    {
    public:
        [[nodiscard]]
        bool initialize(pxsizes viewport, gl::texture2d_resource texture) noexcept
        {
            if (lib.load()) [[likely]]
            {
                lib.texture(texture);
                lib.color(1.0f, 0.5f, 0.5f, 1.0f);
                lib.viewport(viewport);
                return true;
            }

            return false;
        }

        template<class T>
        void draw(const rectangle<T>& rc) const noexcept
        {
            lib.use();
            lib.geometry(rc);
            lib.draw();
        }

    private:
        shader_embed::luminance_texture lib{};
    };

    [[nodiscard]]
    inline gl::texture2d make_test_lumpixmap_texture(pxsizes sizes) noexcept
    {
        using pixmap_t = lumpixmap;

        pixmap_t tex_mem{ sizes };
        if (!tex_mem)
        {
            e_debug("out of memory");
            return {};
        }

        {
            using default_gen_t = std::decay_t<decltype(std::invoke(std::declval<std::default_random_engine&>()))>;
            static_assert(std::is_unsigned_v<default_gen_t>);
            static constexpr auto alignment_gen = sizeof(default_gen_t);
            static_assert(alignment_gen <= pixmap_t::buffer_type::alignment);
            static constexpr bool alignment_gen_is_64bit = (8uz == alignment_gen);
            using random_engine = std::conditional_t<alignment_gen_is_64bit, std::mt19937_64, std::default_random_engine>;
            using gen_t = std::conditional_t<alignment_gen_is_64bit, uint64_t, default_gen_t>;

            random_engine content_generator{};

            const byte_buffer_view mem{ tex_mem };
            auto it = mem.begin();
            const auto end = it + size_align<alignment_gen>(mem.size());
            for (; it < end; it += alignment_gen)
            {
                const auto value = narrow<gen_t>(content_generator());
                memcpy(it, &value, alignment_gen);
            }
            D_ASSERT(end == it);
        }

        auto texture = gl::create_texture2d(tex_mem);
        if (!texture)
        {
            e_debug("create texture error: {}", glGetError());
            return {};
        }

        return texture;
    }
}
