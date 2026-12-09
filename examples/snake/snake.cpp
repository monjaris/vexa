/*=============================================*\

 vexa implementation of snake

 Copyright (c) 03.09.2026 @btwmarcel

\*=============================================*/

#include <cstddef>
#include <deque>
#include <algorithm>
#include <filesystem>
#include <iterator>
#include <random>
#include <string>
#include <format>
#include "vexa/vexa.hpp"

using namespace vexa;

constexpr int BOARD_W = 16;
constexpr int BOARD_H = 16;

constexpr int WINDOW_W = 800;
constexpr int WINDOW_H = 800;

constexpr int MOVE_INTERVAL = 150; // miliseconds
constexpr int OVERLAY_ALPHA = 145;

constexpr float cell_width = (float)WINDOW_W / BOARD_W;
constexpr float cell_height = (float)WINDOW_H / BOARD_H;

constexpr ColorF32 HEAD_COLOR{0.5f, 1.0f, 0.0f};

// copy pasted from tests/main.cpp
std::filesystem::path findProjectRoot() {
    std::filesystem::path current = os::execPath().cstr();

    while (!current.empty()) {
        if (std::filesystem::exists(current / "xmake.lua")) {
            return current;
        }

        const std::filesystem::path parent = current.parent_path();

        if (parent == current) {
            break;
        }

        current = parent;
    }

    return {};
}

Vec2 text_center(const Font& font, const char* text, int32 offset_y = 0) {
    auto measured = font.measure(text);

    return {(WINDOW_W - measured.x) / 2.0f, (WINDOW_H - measured.y) / 2.0f + offset_y};
}

struct Cell {
    int x;
    int y;

    bool operator==(const Cell&) const = default;
};

class Snake {
    std::deque<Cell> self = {
        {BOARD_W / 2, BOARD_H / 2},
    };
    time::Date last_move = time::now();
    int dX = 1;
    int dY = 0;

    std::deque<Cell> direction_queue;

public:
    bool Tick() {
        if (last_move.elapsed().millis() < MOVE_INTERVAL)
            return false;

        if (!direction_queue.empty()) {
            dX = direction_queue.front().x;
            dY = direction_queue.front().y;
            direction_queue.pop_front();
        }

        self.push_front(NextHead());

        last_move = time::now();
        return true;
    }

    void Draw(Renderer& gfx) const {
        for (std::size_t i = 0; i < self.size(); ++i) {
            const auto& cell = self[i];

            gfx.rectFill(Rect{cell.x * cell_width, cell.y * cell_height, cell_width, cell_height},
                         i == 0 ? HEAD_COLOR : ColorF32::GREEN);
        }
    }

    Cell NextHead() const {
        Cell new_head{self.front().x + dX, self.front().y + dY};

        // Wall wrap-around
        if (new_head.x < 0)
            new_head.x = BOARD_W - 1;
        else if (new_head.x >= BOARD_W)
            new_head.x = 0;

        if (new_head.y < 0)
            new_head.y = BOARD_H - 1;
        else if (new_head.y >= BOARD_H)
            new_head.y = 0;

        return new_head;
    }

    void SetDirection(int x, int y) {
        int checkX = dX;
        int checkY = dY;

        if (!direction_queue.empty()) {
            checkX = direction_queue.back().x;
            checkY = direction_queue.back().y;
        }

        if (x == checkX && y == checkY)
            return;

        if (self.size() > 1 && x == -checkX && y == -checkY)
            return;

        if (direction_queue.size() >= 2)
            return;

        direction_queue.push_back({x, y});
    }

    std::size_t Length() const {
        return self.size();
    }

    bool Intersects(const Cell& cell) const {
        return std::any_of(self.begin(), self.end(), [&](const Cell& part) {
            return part == cell;
        });
    }

    bool HitSelf() const {
        return std::any_of(std::next(self.begin()), self.end(), [&](const Cell& cell) {
            return cell == self.front();
        });
    }

    const Cell& Head() const {
        return self.front();
    }

    void PopTail() {
        self.pop_back();
    }

    void ResetTimer() {
        last_move = time::now();
    }

    void Reset() {
        self = {{BOARD_W / 2, BOARD_H / 2}};
        dX = 1;
        dY = 0;
        direction_queue.clear();
        last_move = time::now();
    }
};

class Food {
    std::random_device rd;
    std::mt19937 gen;

    std::uniform_int_distribution<int> distX;
    std::uniform_int_distribution<int> distY;

public:
    Cell position{};

    Food() : gen(rd()), distX(0, BOARD_W - 1), distY(0, BOARD_H - 1) {}

    bool Respawn(const Snake& snake) {
        if (snake.Length() >= BOARD_W * BOARD_H)
            return false;

        Cell new_pos;

        do {
            new_pos = {distX(gen), distY(gen)};
        } while (snake.Intersects(new_pos));

        position = new_pos;
        return true;
    }

    void Draw(Renderer& gfx) const {
        gfx.rectFill(
            Rect{position.x * cell_width, position.y * cell_height, cell_width, cell_height},
            ColorF32::RED);
    }
};

enum class GameState { Paused, Running, Over, Quit };

enum class GameOverReason { None, Won, SelfCollision };

class GameOverlay {
    Font font;

public:
    void Init() {
        auto font_path = findProjectRoot().append("examples/snake/LiberationSans-Regular.ttf");
        font = Font::Load(font_path.c_str(),
                          32);
    }

    void Draw(Renderer& gfx, GameState state, GameOverReason reason, std::size_t snake_length) {
        std::string header;
        switch (state) {
        case GameState::Paused:
            header = "Paused (press P to unpause)";
            break;
        case GameState::Over:
            switch (reason) {
            case GameOverReason::Won:
                header = "You win!";
                break;
            case GameOverReason::SelfCollision:
                header = "Game over!";
                break;
            default:
                break;
            }
            break;

        default:
            return;
        }

        gfx.rectFill(Rect(0, 0, WINDOW_W, WINDOW_H), Color(0, 0, 0, OVERLAY_ALPHA));

        constexpr int32 line_step = 48;

        auto header_pos = text_center(font, header.c_str(), -line_step);

        auto score = std::format("Score: {}", snake_length - 1);
        auto score_pos = text_center(font, score.c_str(), 0);

        auto keys = "Press R to restart, ESC to quit";
        auto keys_pos = text_center(font, keys, line_step);

        gfx.drawText(font, header, header_pos, Color::WHITE);
        gfx.drawText(font, score, score_pos, Color::WHITE);
        gfx.drawText(font, keys, keys_pos, Color::WHITE);
    }
};

class Game {
    Food food;
    Snake snake;
    Window window;

    GameState state = GameState::Running;
    GameOverReason over_reason = GameOverReason::None;
    GameOverlay overlay;

    void Render() {
        auto& gfx = window.renderer();
        gfx.start(Color::BLACK);

        snake.Draw(gfx);
        food.Draw(gfx);
        DrawGrid();
        overlay.Draw(gfx, state, over_reason, snake.Length());

        gfx.finish();
    }

    void Tick() {
        if (state != GameState::Running)
            return;
        if (!snake.Tick())
            return;

        bool ate = snake.Head() == food.position;

        if (ate) {
            if (!food.Respawn(snake)) {
                state = GameState::Over;
                over_reason = GameOverReason::Won;
                return;
            }
        } else {
            snake.PopTail();
        }

        if (snake.HitSelf()) {
            over_reason = GameOverReason::SelfCollision;
            state = GameState::Over;
        }
    }

    void DrawGrid() {
        auto& gfx = window.renderer();
        for (int x = 0; x <= BOARD_W; ++x) {
            float px = x * cell_width;

            gfx.rectFill(Rect{px, 0, 1, WINDOW_H}, ColorF32{0.15f, 0.15f, 0.15f, 1.0f});
        }

        for (int y = 0; y <= BOARD_H; ++y) {
            float py = y * cell_height;

            gfx.rectFill(Rect{0, py, WINDOW_W, 1}, ColorF32{0.15f, 0.15f, 0.15f, 1.0f});
        }
    }

    void HandleEvent(Event e) {
        switch (e.type()) {
        case Event::QUIT:
            state = GameState::Quit;
            break;

        case Event::KEY_DOWN: {
            if (state == GameState::Running) { // prevent queueing inputs when game is paused
                switch (e.kb().key) {
                case Key::W:
                case Key::UP:
                    snake.SetDirection(0, -1);
                    break;

                case Key::A:
                case Key::LEFT:
                    snake.SetDirection(-1, 0);
                    break;

                case Key::S:
                case Key::DOWN:
                    snake.SetDirection(0, 1);
                    break;

                case Key::D:
                case Key::RIGHT:
                    snake.SetDirection(1, 0);
                    break;
                default:
                    break;
                }
            }
            switch (e.kb().key) {
            case Key::ESC:
                state = GameState::Quit;
                break;

            case Key::P:
                if (state == GameState::Running) {
                    state = GameState::Paused;
                } else if (state == GameState::Paused) {
                    state = GameState::Running;
                    snake.ResetTimer();
                }
                break;

            case Key::R:
                Reset();
                break;

            default:
                break;
            }
        } break;

        default:
            break;
        }
    }

public:
    Game() {
        initVX(Subsys::VIDEO | Subsys::FONT);
        overlay.Init();
        food.Respawn(snake);
    }

    void Reset() {
        snake.Reset();
        food.Respawn(snake);
        state = GameState::Running;
        over_reason = GameOverReason::None;
    }

    void Run() {
        window = Window{}
                     .setSize({WINDOW_W, WINDOW_H})
                     .setTitle("Snake")
                     .setRenderer(Renderer::Cfg{})
                     .create();

        constexpr auto frame_time = time::Millis{16.6f};

        while (true) {
            auto frame_begin = time::now();

            while (auto event = Event::Poll()) {
                HandleEvent(*event);
            }

            if (state == GameState::Quit)
                break;

            Tick();

            Render();

            auto elapsed = frame_begin.elapsed().millis();
            auto remaining = frame_time.millis() - elapsed;

            if (remaining > 0)
                time::sleep(time::Millis{remaining});
        }
    }
};

int main() {
    Game game;
    game.Run();
}
