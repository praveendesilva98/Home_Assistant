#include "gui_manager.h"
#include "lvgl.h"
#include <SDL2/SDL.h>
#include <iostream>

static SDL_Window* sdl_window = nullptr;
static SDL_Renderer* sdl_renderer = nullptr;
static SDL_Texture* sdl_texture = nullptr;
static lv_display_t* lv_disp = nullptr;
static lv_color_t* fb_buffer = nullptr;
static lv_indev_t* mouse_indev = nullptr;

static const int SCREEN_WIDTH = 800;
static const int SCREEN_HEIGHT = 480;

static void sdl_flush_cb(lv_display_t* disp, const lv_area_t* /*area*/, uint8_t* px_map)
{
    SDL_UpdateTexture(sdl_texture, nullptr, px_map, SCREEN_WIDTH * sizeof(lv_color_t));
    SDL_RenderClear(sdl_renderer);
    SDL_RenderCopy(sdl_renderer, sdl_texture, nullptr, nullptr);
    SDL_RenderPresent(sdl_renderer);
    lv_display_flush_ready(disp);
}

static void mouse_read_cb(lv_indev_t* /*indev*/, lv_indev_data_t* data)
{
    int win_x, win_y;
    Uint32 buttons = SDL_GetMouseState(&win_x, &win_y);

    float logical_x, logical_y;
    SDL_RenderWindowToLogical(sdl_renderer, win_x, win_y, &logical_x, &logical_y);

    data->point.x = (lv_coord_t)logical_x;
    data->point.y = (lv_coord_t)logical_y;
    data->state = (buttons & SDL_BUTTON(SDL_BUTTON_LEFT)) ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;

    if (data->state == LV_INDEV_STATE_PRESSED)
    {
        std::cout << "Click at window(" << win_x << "," << win_y
                   << ") -> logical(" << logical_x << "," << logical_y << ")" << std::endl;
    }
}

GuiManager::GuiManager()
    : label_time(nullptr), label_date(nullptr), label_weather(nullptr),
      label_claude_response(nullptr), label_status(nullptr),
      btn_light_toggle(nullptr), btn_light_label(nullptr),
      btn_talk(nullptr), btn_talk_label(nullptr),
      light_state(false)
{
}

GuiManager::~GuiManager()
{
    if (sdl_renderer) SDL_DestroyRenderer(sdl_renderer);
    if (sdl_window) SDL_DestroyWindow(sdl_window);
    SDL_Quit();
}

bool GuiManager::init()
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << "SDL init failed: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    SDL_SetHint(SDL_HINT_VIDEO_HIGHDPI_DISABLED, "1");

    sdl_window = SDL_CreateWindow("Home Assistant",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    sdl_renderer = SDL_CreateRenderer(sdl_window, -1, SDL_RENDERER_ACCELERATED);
    SDL_RenderSetLogicalSize(sdl_renderer, SCREEN_WIDTH, SCREEN_HEIGHT);

    sdl_texture = SDL_CreateTexture(sdl_renderer, SDL_PIXELFORMAT_RGB565,
        SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

    lv_init();

    fb_buffer = new lv_color_t[SCREEN_WIDTH * SCREEN_HEIGHT];

    lv_disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_display_set_flush_cb(lv_disp, sdl_flush_cb);
    lv_display_set_buffers(lv_disp, fb_buffer, nullptr,
        SCREEN_WIDTH * SCREEN_HEIGHT * sizeof(lv_color_t), LV_DISPLAY_RENDER_MODE_FULL);

    mouse_indev = lv_indev_create();
    lv_indev_set_type(mouse_indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(mouse_indev, mouse_read_cb);

    lv_obj_t* scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, lv_color_hex(0x14141f), 0);

    lv_obj_t* lbl_time = lv_label_create(scr);
    lv_obj_set_style_text_color(lbl_time, lv_color_white(), 0);
    lv_obj_set_style_text_font(lbl_time, &lv_font_montserrat_44, 0);
    lv_label_set_text(lbl_time, "--:--:--");
    lv_obj_align(lbl_time, LV_ALIGN_TOP_MID, 0, 15);
    label_time = lbl_time;

    lv_obj_t* lbl_date = lv_label_create(scr);
    lv_obj_set_style_text_color(lbl_date, lv_color_hex(0xcccccc), 0);
    lv_obj_set_style_text_font(lbl_date, &lv_font_montserrat_18, 0);
    lv_label_set_text(lbl_date, "Loading date...");
    lv_obj_align(lbl_date, LV_ALIGN_TOP_MID, 0, 70);
    label_date = lbl_date;

    lv_obj_t* weather_panel = lv_obj_create(scr);
    lv_obj_set_size(weather_panel, 280, 100);
    lv_obj_align(weather_panel, LV_ALIGN_TOP_LEFT, 20, 110);
    lv_obj_set_style_bg_color(weather_panel, lv_color_hex(0x22223a), 0);
    lv_obj_set_style_radius(weather_panel, 12, 0);
    lv_obj_set_style_border_width(weather_panel, 0, 0);

    lv_obj_t* lbl_weather = lv_label_create(weather_panel);
    lv_obj_set_style_text_color(lbl_weather, lv_color_hex(0x4fd1ff), 0);
    lv_obj_set_style_text_font(lbl_weather, &lv_font_montserrat_20, 0);
    lv_label_set_long_mode(lbl_weather, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(lbl_weather, 240);
    lv_label_set_text(lbl_weather, "Loading...");
    lv_obj_center(lbl_weather);
    label_weather = lbl_weather;

    lv_obj_t* btn = lv_button_create(scr);
    lv_obj_set_size(btn, 200, 100);
    lv_obj_align(btn, LV_ALIGN_TOP_RIGHT, -20, 110);
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x3a3a4a), 0);
    lv_obj_set_style_radius(btn, 12, 0);
    lv_obj_add_event_cb(btn, (lv_event_cb_t)lightButtonCallback, LV_EVENT_CLICKED, this);
    btn_light_toggle = btn;

    lv_obj_t* btn_lbl = lv_label_create(btn);
    lv_obj_set_style_text_font(btn_lbl, &lv_font_montserrat_20, 0);
    lv_label_set_text(btn_lbl, "Light: OFF");
    lv_obj_center(btn_lbl);
    btn_light_label = btn_lbl;

    lv_obj_t* talk_btn = lv_button_create(scr);
    lv_obj_set_size(talk_btn, 240, 90);
    lv_obj_align(talk_btn, LV_ALIGN_CENTER, 0, 20);
    lv_obj_set_style_bg_color(talk_btn, lv_color_hex(0x2e7dd6), 0);
    lv_obj_set_style_radius(talk_btn, 16, 0);
    lv_obj_add_event_cb(talk_btn, (lv_event_cb_t)talkButtonCallback, LV_EVENT_CLICKED, this);
    btn_talk = talk_btn;

    lv_obj_t* talk_lbl = lv_label_create(talk_btn);
    lv_obj_set_style_text_font(talk_lbl, &lv_font_montserrat_24, 0);
    lv_label_set_text(talk_lbl, "Talk to Claude");
    lv_obj_center(talk_lbl);
    btn_talk_label = talk_lbl;

    lv_obj_t* lbl_status = lv_label_create(scr);
    lv_obj_set_style_text_color(lbl_status, lv_color_hex(0x999999), 0);
    lv_obj_set_style_text_font(lbl_status, &lv_font_montserrat_16, 0);
    lv_label_set_text(lbl_status, "Idle");
    lv_obj_align(lbl_status, LV_ALIGN_CENTER, 0, 80);
    label_status = lbl_status;

    lv_obj_t* lbl_claude = lv_label_create(scr);
    lv_obj_set_style_text_color(lbl_claude, lv_color_white(), 0);
    lv_obj_set_style_text_font(lbl_claude, &lv_font_montserrat_16, 0);
    lv_label_set_long_mode(lbl_claude, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(lbl_claude, 740);
    lv_label_set_text(lbl_claude, "Press \"Talk to Claude\" and speak.");
    lv_obj_align(lbl_claude, LV_ALIGN_BOTTOM_MID, 0, -20);
    label_claude_response = lbl_claude;

    return true;
}

void GuiManager::lightButtonCallback(void* event)
{
    lv_event_t* e = static_cast<lv_event_t*>(event);
    GuiManager* self = static_cast<GuiManager*>(lv_event_get_user_data(e));
    self->light_state = !self->light_state;
    self->setLightState(self->light_state);
    if (self->on_light_toggle) self->on_light_toggle(self->light_state);
}

void GuiManager::talkButtonCallback(void* event)
{
    lv_event_t* e = static_cast<lv_event_t*>(event);
    GuiManager* self = static_cast<GuiManager*>(lv_event_get_user_data(e));
    if (self->on_talk_pressed) self->on_talk_pressed();
}

void GuiManager::tick()
{
    lv_timer_handler();
    SDL_Event e;
    while (SDL_PollEvent(&e))
    {
        if (e.type == SDL_QUIT) exit(0);
    }
    SDL_Delay(5);
}

void GuiManager::setTime(const std::string& s) { lv_label_set_text(static_cast<lv_obj_t*>(label_time), s.c_str()); }
void GuiManager::setDate(const std::string& s) { lv_label_set_text(static_cast<lv_obj_t*>(label_date), s.c_str()); }
void GuiManager::setWeather(const std::string& s) { lv_label_set_text(static_cast<lv_obj_t*>(label_weather), s.c_str()); }
void GuiManager::setClaudeResponse(const std::string& s) { lv_label_set_text(static_cast<lv_obj_t*>(label_claude_response), s.c_str()); }

void GuiManager::setStatus(AssistantState state)
{
    const char* text = "Idle";
    switch (state)
    {
        case AssistantState::IDLE:          text = "Idle"; break;
        case AssistantState::LISTENING:     text = "Listening..."; break;
        case AssistantState::TRANSCRIBING:  text = "Transcribing..."; break;
        case AssistantState::THINKING:      text = "Thinking..."; break;
        case AssistantState::SPEAKING:      text = "Speaking..."; break;
    }
    lv_label_set_text(static_cast<lv_obj_t*>(label_status), text);

    bool busy = (state != AssistantState::IDLE);
    if (busy)
        lv_obj_add_state(static_cast<lv_obj_t*>(btn_talk), LV_STATE_DISABLED);
    else
        lv_obj_clear_state(static_cast<lv_obj_t*>(btn_talk), LV_STATE_DISABLED);
}

void GuiManager::setLightState(bool on)
{
    light_state = on;
    lv_label_set_text(static_cast<lv_obj_t*>(btn_light_label), on ? "Light: ON" : "Light: OFF");
    lv_obj_set_style_bg_color(static_cast<lv_obj_t*>(btn_light_toggle),
        on ? lv_color_hex(0xffcc00) : lv_color_hex(0x3a3a4a), 0);
}

void GuiManager::setLightToggleCallback(std::function<void(bool)> callback) { on_light_toggle = callback; }
void GuiManager::setTalkCallback(std::function<void()> callback) { on_talk_pressed = callback; }