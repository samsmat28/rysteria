// Copyright (C) 2024 Paul Johnson
// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <Client/Ui/Ui.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <Client/Game.h>
#include <Client/InputData.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Ui/Engine.h>

#include <Shared/Utilities.h>

static uint8_t mc_updates_open = 0;
static uint8_t changelog_container_should_show(struct rr_ui_element *this,
                                               struct rr_game *game)
{
    return mc_updates_open == 1 && !game->simulation_ready;
}

static void changelog_container_animate(struct rr_ui_element *this,
                                        struct rr_game *game)
{
    this->width = this->abs_width;
    this->height = this->abs_height;
    rr_renderer_translate(
        game->renderer, -(this->x + this->abs_width / 2) * 2 * this->animation,
        0);
}

static void inventory_toggle_on_render(struct rr_ui_element *this,
                                       struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    if (game->focused == this)
        renderer->state.filter.amount = 0.2;
    rr_renderer_scale(renderer, renderer->scale);
    rr_renderer_set_fill(renderer, this->fill);
    renderer->state.filter.amount += 0.2;
    rr_renderer_set_stroke(renderer, this->fill);
    rr_renderer_set_line_width(renderer, 6);
    rr_renderer_set_line_cap(renderer, 1);
    rr_renderer_begin_path(renderer);
    rr_renderer_round_rect(renderer, -this->width / 2, -this->height / 2,
                           this->width, this->height, 6);
    rr_renderer_fill(renderer);
    rr_renderer_stroke(renderer);
}

static void changelog_toggle_button_on_event(struct rr_ui_element *this,
                                             struct rr_game *game)
{
    if (game->pressed != this)
        return;
    if (game->input_data->mouse_buttons_up_this_tick & 1)
    {
        if (mc_updates_open == 1)
            mc_updates_open = 0;
        else
            mc_updates_open = 1;
    }
}

static void changelog_divider_on_render(struct rr_ui_element *this,
                                        struct rr_game *game)
{
    struct rr_renderer *renderer = game->renderer;
    if (this->container->resizeable)
    {
        struct rr_ui_container_metadata *data = this->container->data;
        if (this->abs_width <
            this->container->abs_width - data->outer_spacing * 2)
            this->abs_width =
                this->container->abs_width - data->outer_spacing * 2;
    }
    rr_renderer_scale(renderer, renderer->scale);
    rr_renderer_set_stroke(renderer, this->fill);
    rr_renderer_set_line_width(renderer, this->abs_height / 2);
    rr_renderer_begin_path(renderer);
    rr_renderer_move_to(renderer, -this->abs_width / 2, 0);
    rr_renderer_line_to(renderer, this->abs_width / 2, 0);
    rr_renderer_stroke(renderer);
}

static struct rr_ui_element *changelog_divider_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->abs_height = this->height = 10;
    this->abs_width = this->width = 100;
    rr_ui_set_background(this, 0x40000000);
    this->on_render = changelog_divider_on_render;
    return this;
}

static uint8_t changelog_button_should_show(struct rr_ui_element *this,
                                            struct rr_game *game)
{
    return !game->simulation_ready;
}

static void mc_updates_btn_render(struct rr_ui_element *this, struct rr_game *game)
{
    struct rr_renderer *r = game->renderer;
    int hov = (game->focused == this);
    int open = (mc_updates_open == 1);
    float w = this->abs_width;
    float h = this->abs_height;
    float hw = w * 0.5f;
    float hh = h * 0.5f;
    float ox = open ? 2.0f : 0.0f;
    float oy = open ? 2.0f : 0.0f;

    rr_renderer_scale(r, r->scale);

    // Чёрная пиксельная рамка Minecraft
    rr_renderer_set_fill(r, 0xff111111);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw - 3.0f + ox, -hh - 3.0f + oy, w + 6.0f, h + 6.0f);
    rr_renderer_fill(r);

    // Изумрудно-каменный фон кнопки
    rr_renderer_set_fill(r, hov ? 0xff4ea832 : (open ? 0xff3b8526 : 0xff5a6e58));
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw + ox, -hh + oy, w, h);
    rr_renderer_fill(r);

    // 3D-фаска блока Minecraft
    rr_renderer_set_fill(r, 0x66b8f28a);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw + ox, -hh + oy, w, 3.0f);
    rr_renderer_rect(r, -hw + ox, -hh + oy, 3.0f, h);
    rr_renderer_fill(r);

    rr_renderer_set_fill(r, 0x77000000);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw + ox, hh - 3.0f + oy, w, 3.0f);
    rr_renderer_rect(r, hw - 3.0f + ox, -hh + oy, 3.0f, h);
    rr_renderer_fill(r);

    // Текст "Updates" с пиксельной тенью
    rr_renderer_set_text_baseline(r, 1);
    rr_renderer_set_text_align(r, 1);
    rr_renderer_set_text_size(r, h * 0.46f);
    rr_renderer_set_fill(r, 0xff222222);
    rr_renderer_begin_path(r);
    rr_renderer_fill_text(r, "Updates", ox + 2.5f, oy + 2.5f);

    rr_renderer_set_fill(r, hov ? 0xffffff55 : 0xffffffff);
    rr_renderer_begin_path(r);
    rr_renderer_fill_text(r, "Updates", ox, oy);

    if (open) {
        float px = -48.0f, py = 32.0f, pw = 520.0f, ph = 215.0f;
        rr_renderer_set_fill(r, 0xee1c1c1c);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, px - 4.0f, py - 4.0f, pw + 8.0f, ph + 8.0f);
        rr_renderer_fill(r);

        rr_renderer_set_fill(r, 0xff2b2b2b);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, px, py, pw, ph);
        rr_renderer_fill(r);

        rr_renderer_set_stroke(r, 0xff59a838);
        rr_renderer_set_line_width(r, 3.0f);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, px, py, pw, ph);
        rr_renderer_stroke(r);

        rr_renderer_set_text_align(r, 0);
        rr_renderer_set_text_size(r, 18);
        rr_renderer_set_fill(r, 0xff55ff55);
        rr_renderer_begin_path(r);
        rr_renderer_fill_text(r, "Update 11/29/2026 - Minecraft 5-in-1:", px + 16.0f, py + 24.0f);

        rr_renderer_set_text_size(r, 14);
        rr_renderer_set_fill(r, 0xffffffff);
        const char *lines[5] = {
            "- 5 Biomes in 1 World: MAIN, FOREST, DESERT, WINTER, JUNGLE",
            "- 8 narrow tunnels connecting all 5 biomes",
            "- World Map toggle button (M) with biome labels",
            "- Minecraft grass-block button & Updates menu",
            "- Removed Ant Hell PvP server & disabled mob waves"
        };
        for (int i = 0; i < 5; i++) {
            rr_renderer_begin_path(r);
            rr_renderer_fill_text(r, lines[i], px + 16.0f, py + 56.0f + i * 28.0f);
        }
    }
}

struct rr_ui_element *rr_ui_changelog_toggle_button_init()
{
    struct rr_ui_element *this = rr_ui_element_init();
    this->abs_width = this->width = 96;
    this->abs_height = this->height = 44;
    this->on_render = mc_updates_btn_render;
    this->on_event = changelog_toggle_button_on_event;
    this->should_show = changelog_button_should_show;
    return this;
}

struct rr_ui_element *rr_ui_changelog_container_init()
{
    struct rr_ui_element *this = rr_ui_pad(
        rr_ui_set_background(
            rr_ui_v_pad(
                rr_ui_set_justify(
                    rr_ui_v_container_init(
                        rr_ui_container_init(), 10, 10,
                        rr_ui_text_init("Changelog", 36, 0xffffffff),
                        rr_ui_scroll_container_init(
                            rr_ui_justify_all(
                                rr_ui_v_container_init(
                                    rr_ui_container_init(), 10, 10,
                                    rr_ui_text_init("11/29/2026", 24,
                                                0xff55ff55),
                                rr_ui_static_space_init(10),
                                rr_ui_text_init("- Minecraft 5-in-1 World: MAIN, FOREST, DESERT, WINTER & JUNGLE", 16,
                                                0xffffffff),
                                rr_ui_text_init("- Added 8 narrow tunnels connecting all 5 biomes", 16,
                                                0xffffffff),
                                rr_ui_text_init("- Added World Map toggle button (M) with biome labels", 16,
                                                0xffffffff),
                                rr_ui_text_init("- Styled Minecraft grass-block button & updated Changelog", 16,
                                                0xffffffff),
                                rr_ui_text_init("- Removed Ant Hell PvP server & disabled mob waves", 16,
                                                0xffffffff),
                                changelog_divider_init(),
                                rr_ui_text_init("7/29/2023", 24,
                                                    0xffffffff),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init("Petas now act as one "
                                                    "entity before being shot",
                                                    16, 0xffffffff),
                                    rr_ui_text_init("Buffed peas", 16,
                                                    0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("7/28/2023", 24,
                                                    0xffffffff),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init("Pteranodon now does not "
                                                    "shoot while chasing",
                                                    16, 0xffffffff),
                                    rr_ui_text_init(
                                        "Death cameras now follows seed and "
                                        "other alive players",
                                        16, 0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("7/27/2023", 24,
                                                    0xffffffff),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init(
                                        "Create seed. drops from fern", 16,
                                        0xffffffff),
                                    rr_ui_text_init("Change drop rates", 16,
                                                    0xffffffff),
                                    changelog_divider_init(),
                                    rr_ui_text_init("2/13/2023", 24,
                                                    0xffffffff),
                                    rr_ui_static_space_init(10),
                                    rr_ui_text_init(
                                        "We have began working on a new game "
                                        "called rrolf.io",
                                        16, 0xffffffff),
                                    rr_ui_text_init("I heard it's about dinos",
                                                    16, 0xffffffff),
                                    NULL),
                                -1),
                            300),
                        NULL),
                    -1, -1),
                80),
            0x40ffffff),
        10);
    this->animate = changelog_container_animate;
    this->should_show = changelog_container_should_show;
    return this;
}
