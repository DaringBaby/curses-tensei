#include "include/renderer.h"
#include "include/maps.h"

int is_wall(int x, int y) {
    if (x < 0 || x >= MAP_W || y < 0 || y >= MAP_H) return 1;
    return maps[current_map].minimap[y][x] == 1;
}

void draw_front_wall(WINDOW *win, int x1, int y1, int x2, int y2, char fill) {
    for (int y = y1; y <= y2; y++) {
        for (int x = x1; x <= x2; x++) {
            char c = fill;
            if (y == y1 || y == y2) c = '-';
            if (x == x1 || x == x2) c = '|';
            if ((x == x1 || x == x2) && (y == y1 || y == y2)) c = '+';
            mvwaddch(win, y, x, c);
        }
    }
}

void draw_side_wall(WINDOW *win, int is_left, int outer_x, int outer_y, int inner_x, int inner_y, char fill) {
    int start_x = is_left ? outer_x : inner_x;
    int end_x   = is_left ? inner_x : outer_x;

    for (int x = start_x; x <= end_x; x++) {
        float t = (float)(x - outer_x) / (float)(inner_x - outer_x);
        int top_y = outer_y + (int)(t * (inner_y - outer_y));
        int bot_y = (GAME_HEIGHT - 1) - top_y;

        for (int y = top_y; y <= bot_y; y++) {
            char c = fill;
            if (y == top_y) c = is_left ? '\\' : '/';
            else if (y == bot_y) c = is_left ? '/' : '\\';
            else if (x == start_x || x == end_x) c = '|';
            mvwaddch(win, y, x, c);
        }
    }
}

void draw_side_opening(WINDOW *win, int is_left, int outer_x, int outer_y, int inner_x, int inner_y, char fill) {
    int start_x = is_left ? outer_x : inner_x;
    int end_x   = is_left ? inner_x : outer_x;

    for (int x = start_x; x <= end_x; x++) {
        for (int y = inner_y; y <= (GAME_HEIGHT - 1) - inner_y; y++) {
            char c = fill;
            if (y == inner_y || y == (GAME_HEIGHT - 1) - inner_y) c = '-';
            if (x == inner_x) c = '|';
            mvwaddch(win, y, x, c);
        }
    }
}

void render_view(WINDOW *win, Player p) {
    werase(win);
    box(win, 0, 0);

    int px[4] = {1,  8, 14, 19};
    int py[4] = {1,  4,  7,  9};
    char shades[3] = {'.', ':', '#'};

    int f_dx = dx[p.dir], f_dy = dy[p.dir];
    int l_dx = dx[(p.dir + 3) % 4], l_dy = dy[(p.dir + 3) % 4];
    int r_dx = dx[(p.dir + 1) % 4], r_dy = dy[(p.dir + 1) % 4];

    for (int d = 2; d >= 0; d--) {
        int cx = p.x + f_dx * d;
        int cy = p.y + f_dy * d;

        int ox = px[d],     oy = py[d];
        int ix = px[d + 1], iy = py[d + 1];

        if (is_wall(cx + l_dx, cy + l_dy)) {
            draw_side_wall(win, 1, ox, oy, ix, iy, shades[d]);
        } else if (is_wall(cx + l_dx + f_dx, cy + l_dy + f_dy)) {
            draw_side_opening(win, 1, ox, oy, ix, iy, ' ');
        }
        
        if (is_wall(cx + r_dx, cy + r_dy)) {
            draw_side_wall(win, 0, GAME_WIDTH - 1 - ox, oy, GAME_WIDTH - 1 - ix, iy, shades[d]);
        } else if (is_wall(cx + r_dx + f_dx, cy + r_dy + f_dy)) {
            draw_side_opening(win, 0, GAME_WIDTH - 1 - ox, oy, GAME_WIDTH - 1 - ix, iy, ' ');
        }

        if (is_wall(cx + f_dx, cy + f_dy)) {
            draw_front_wall(win, ix, iy, GAME_WIDTH - 1 - ix, GAME_HEIGHT - 1 - iy, shades[d]);
            if (d == 0) {
                int event_id = check_event_present(current_map, p.x, p.y);
                if (event_id > 0 && check_event(event_id) == EventType::CHEST) {
                    draw_chest(win, check_opened_chest(event_id));
                }
                int front_event = check_event_present(current_map, cx + f_dx, cy + f_dy);
                if (front_event > 0 && check_event(front_event) == EventType::WARP) {
                    Event* warp = get_event_by_id(front_event);
                    if (warp != nullptr) {
                        draw_warp(win, warp->warp_type);
                    }
                }
            }
        }
        if (d == 0) {
            int event_id = check_event_present(current_map, p.x, p.y);
            if (event_id > 0 && check_event(event_id) == EventType::PERSON) {
                draw_person(win);
            }
        }
    }

    wrefresh(win);
}

void draw_person(WINDOW *win) {
    const int H = 8;
    const int W = 20;

    const char* sprite[H] = {
        "       .---.        ",
        "      /~~~~~\\       ",
        "      | o o |       ",
        "      |  ~  |       ",
        "      '-._.-'       ",
        "      ./| |\\.       ",
        "     /  | |  \\      ",
        "    /___|_|___\\     "
    };

    int start_y = GAME_HEIGHT - H - 3;
    int start_x = (GAME_WIDTH - W) / 2;

    wattron(win, COLOR_PAIR(4));
    for (int y = 0; y < H; y++) {
        int first_char = -1;
        int last_char = -1;
        for (int x = 0; x < W; x++) {
            if (sprite[y][x] != ' ') {
                if (first_char == -1) first_char = x;
                last_char = x;
            }
        }
        if (first_char != -1) {
            for (int x = first_char; x <= last_char; x++) {
                mvwaddch(win, start_y + y, start_x + x, sprite[y][x]);
            }
        }
    }
    wattroff(win, COLOR_PAIR(4));
    wrefresh(win);
}

void draw_chest(WINDOW *win, bool is_open) {
    const int CHEST_H = 8;
    const int CHEST_W = 20;

    const char* closed_chest[CHEST_H] = {
        "    ____________    ",
        "   /   ______   \\   ",
        "  /___/______\\___\\  ",
        " |================| ",
        " |======[()]======| ",
        " |   |        |   | ",
        " |   |        |   | ",
        " |___|________|___| "
    };

    const char* open_chest[CHEST_H] = {
        "   ______________   ",
        "  /              \\  ",
        " |================| ",
        "  \\______________/  ",
        " |   |  *.:.* |   | ",
        " |===|========|===| ",
        " |   |        |   | ",
        " |___|________|___| "
    };

    const char** sprite = is_open ? open_chest : closed_chest;


    int start_y = GAME_HEIGHT - CHEST_H - 3;
    int start_x = (GAME_WIDTH - CHEST_W) / 2;

    wattron(win, COLOR_PAIR(4));
    for (int y = 0; y < CHEST_H; y++) {
        int first_char = -1, last_char = -1;
        for (int x = 0; x < CHEST_W; x++) {
            if (sprite[y][x] != ' ') {
                if (first_char == -1) first_char = x;
                last_char = x;
            }
        }

        if (first_char != -1) {
            for (int x = first_char; x <= last_char; x++) {
                mvwaddch(win, start_y + y, start_x + x, sprite[y][x]);
            }
        }
    }
    wattroff(win, COLOR_PAIR(4));

    wrefresh(win);
}


void draw_warp(WINDOW *win, WarpType type) {
    const int H = 8;
    const int W = 20;
    const char* sprite[H];

    const char* stairs_up[H] = {
        "                    ",
        "      ________      ",
        "     |________|     ",
        "    |__________|    ",
        "   |____________|   ",
        "  |______________|  ",
        "  |              |  ",
        "  |______________|  "
    };
    
    const char* stairs_down[H] = {
        "  ________________  ",
        " |                | ",
        " |   __________   | ",
        " |  |__________|  | ",
        " |   __________   | ",
        " |  |__________|  | ",
        " |________________| ",
        "                    "
    };
    const char* door[H] = {
        "      ________      ",
        "     /        \\     ",
        "    |  ______  |    ",
        "    | |      | |    ",
        "    | |    o | |    ",
        "    | |      | |    ",
        "    | |______| |    ",
        "    |_|______|_|    "
    };
    const char* teleport[H] = {
        "       .--.         ",
        "     .'    '.       ",
        "    /  .--.  \\      ",
        "   |  (    )  |     ",
        "   |   '--'   |     ",
        "    \\        /      ",
        "     '.____.'       ",
        "                    "
    };

    if (type == WarpType::STAIRS_UP) {
        for (int i = 0; i < H; i++) sprite[i] = stairs_up[i];
    } else if (type == WarpType::STAIRS_DOWN) {
        for (int i = 0; i < H; i++) sprite[i] = stairs_down[i];
    } else if (type == WarpType::DOOR) {
        for (int i = 0; i < H; i++) sprite[i] = door[i];
    } else {
        for (int i = 0; i < H; i++) sprite[i] = teleport[i];
    }

    int start_y = GAME_HEIGHT - H - 3;
    int start_x = (GAME_WIDTH - W) / 2;

    wattron(win, COLOR_PAIR(4));
    for (int y = 0; y < H; y++) {
        int first_char = -1;
        int last_char = -1;
        for (int x = 0; x < W; x++) {
            if (sprite[y][x] != ' ') {
                if (first_char == -1) first_char = x;
                last_char = x;
            }
        }
        if (first_char != -1) {
            for (int x = first_char; x <= last_char; x++) {
                mvwaddch(win, start_y + y, start_x + x, sprite[y][x]);
            }
        }
    }
    wattroff(win, COLOR_PAIR(4));
    wrefresh(win);
}
