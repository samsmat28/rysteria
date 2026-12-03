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

#include <Shared/pb.h>

struct biome_button_metadata
{
    char *text;
    uint8_t pos;
};

static void biome_button_on_event(struct rr_ui_element *this,
                                  struct rr_game *game)
{
    struct biome_button_metadata *data = this->data;
    if (game->input_data->mouse_buttons_up_this_tick & 1)
        rr_game_select_biome(game, data->pos);
    if (game->selected_biome != data->pos)
        game->cursor = rr_game_cursor_pointer;
}

static void draw_pixel_mc_btn(struct rr_renderer *r, float w, float h, uint32_t fill, int is_mc, int hov, int sel)
{
    float hw = w * 0.5f;
    float hh = h * 0.5f;
    float ox = sel ? 2.0f : 0.0f;
    float oy = sel ? 2.0f : 0.0f;

    // Чёрная внешняя пиксельная обводка
    rr_renderer_set_fill(r, 0xff111111);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw - 3.0f + ox, -hh - 3.0f + oy, w + 6.0f, h + 6.0f);
    rr_renderer_fill(r);

    if (is_mc) {
        // Коричневая основа блока земли Minecraft
        rr_renderer_set_fill(r, hov ? 0xff9c6b43 : 0xff866043);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, -hw + ox, -hh + oy, w, h);
        rr_renderer_fill(r);

        // Пиксельные вкрапления камня и тёмной земли
        rr_renderer_set_fill(r, 0xff5c4028);
        for (float px = -hw + 6.0f; px < hw - 8.0f; px += 14.0f) {
            rr_renderer_begin_path(r);
            rr_renderer_rect(r, px + ox, 2.0f + oy, 5.0f, 5.0f);
            rr_renderer_rect(r, px + 6.0f + ox, hh - 8.0f + oy, 4.0f, 4.0f);
            rr_renderer_fill(r);
        }

        // Верхний зелёный слой дёрна (травы) Minecraft
        float grass_h = h * 0.34f;
        rr_renderer_set_fill(r, hov ? 0xff6cc349 : 0xff59a838);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, -hw + ox, -hh + oy, w, grass_h);
        rr_renderer_fill(r);

        // Пиксельные зубчики свисающей травы
        rr_renderer_set_fill(r, 0xff498c2d);
        for (float gx = -hw + 2.0f; gx < hw - 6.0f; gx += 12.0f) {
            rr_renderer_begin_path(r);
            rr_renderer_rect(r, gx + ox, -hh + grass_h + oy, 6.0f, 4.0f);
            rr_renderer_fill(r);
        }
    } else {
        // Классическая каменная кнопка GUI Minecraft для остальных режимов
        rr_renderer_set_fill(r, hov ? 0xff7e88bf : 0xff6e6e6e);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, -hw + ox, -hh + oy, w, h);
        rr_renderer_fill(r);
    }

    // Светлый верхний и левый пиксельный блик (3D-фаска Minecraft)
    rr_renderer_set_fill(r, is_mc ? 0x66b8f28a : 0x66ffffff);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw + ox, -hh + oy, w, 3.0f);
    rr_renderer_rect(r, -hw + ox, -hh + oy, 3.0f, h);
    rr_renderer_fill(r);

    // Тёмная нижняя и правая тень блока
    rr_renderer_set_fill(r, 0x77000000);
    rr_renderer_begin_path(r);
    rr_renderer_rect(r, -hw + ox, hh - 3.0f + oy, w, 3.0f);
    rr_renderer_rect(r, hw - 3.0f + ox, -hh + oy, 3.0f, h);
    rr_renderer_fill(r);

    // Золотая рамка при выборе кнопки
    if (sel) {
        rr_renderer_set_stroke(r, 0xffffd700);
        rr_renderer_set_line_width(r, 2.5f);
        rr_renderer_begin_path(r);
        rr_renderer_rect(r, -hw - 1.5f + ox, -hh - 1.5f + oy, w + 3.0f, h + 3.0f);
        rr_renderer_stroke(r);
    }
}

static void biome_button_on_render(struct rr_ui_element *this, struct rr_game *game)
{
    struct biome_button_metadata *d = this->data;
    struct rr_renderer *r = game->renderer;
    int hov = (game->focused == this);
    int sel = (game->selected_biome == d->pos);
    int is_mc = (d->pos == rr_biome_id_minecraft);

    this->abs_width = 22 + rr_renderer_get_text_size(d->text) * this->abs_height / 2;
    if (this->abs_width < this->abs_height) this->abs_width = this->abs_height;

    rr_renderer_scale(r, r->scale);
    draw_pixel_mc_btn(r, this->abs_width, this->abs_height, this->fill, is_mc, hov, sel);

    float ox = sel ? 3.0f : 0.0f;
    float oy = sel ? 3.0f : 0.0f;
    float tsize = this->abs_height * 0.46f;
    rr_renderer_set_text_baseline(r, 1);
    rr_renderer_set_text_align(r, 1);
    r->state.filter.amount = 0;
    rr_renderer_set_text_size(r, tsize);

    // Жёсткая пиксельная тень текста (+3px вниз-вправо, как в шрифте Minecraft)
    rr_renderer_set_fill(r, 0xff222222);
    rr_renderer_begin_path(r);
    rr_renderer_fill_text(r, d->text, ox + 3.0f, oy + 3.0f);

    rr_renderer_set_fill(r, hov ? 0xffffffa0 : (is_mc ? 0xffffff55 : 0xffe0e0e0));
    rr_renderer_begin_path(r);
    rr_renderer_fill_text(r, d->text, ox, oy);
}

struct rr_ui_element *rr_ui_biome_button_init(char *text, uint32_t fill,
                                              uint8_t pos)
{
    float height = 36;
    struct rr_ui_element *this = rr_ui_element_init();
    struct biome_button_metadata *data = malloc(sizeof *data);
    data->pos = pos;
    data->text = text;
    this->data = data;
    this->abs_height = this->height = height;
    this->abs_width = this->width =
        10 + rr_renderer_get_text_size(text) * height / 2;
    this->on_render = biome_button_on_render;
    this->on_event = biome_button_on_event;
    rr_ui_set_background(this, fill);
    return this;
}
#include <Client/Ui/TitleScreen/Changelog.c>
