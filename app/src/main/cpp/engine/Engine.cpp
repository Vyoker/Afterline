#include "Engine.h"

#include <GLES3/gl3.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <functional>

namespace afterline {
namespace {

constexpr float kPi = 3.14159265F;

float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
float length(Vec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }
Vec2 normalize(Vec2 v) {
    float len = length(v);
    if (len < 0.0001F) return {0.0F, 0.0F};
    return {v.x / len, v.y / len};
}
Color shade(Color c, float f) { return {clampf(c.r * f, 0, 1), clampf(c.g * f, 0, 1), clampf(c.b * f, 0, 1), c.a}; }

unsigned int compileShader(unsigned int type, const char* source) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    return shader;
}

}  // namespace

float Engine::rand01() {
    rng_ ^= rng_ << 13;
    rng_ ^= rng_ >> 17;
    rng_ ^= rng_ << 5;
    return static_cast<float>(rng_ & 0xFFFFFFU) / static_cast<float>(0xFFFFFFU);
}

void Engine::initialize(int width, int height) {
    initialized_ = true;
    glClearColor(0.075F, 0.090F, 0.075F, 1.0F);
    const char* vertexSource =
        "#version 300 es\n"
        "layout(location=0) in vec2 aPos;\n"
        "layout(location=1) in vec4 aColor;\n"
        "uniform vec2 uResolution;\n"
        "out vec4 vColor;\n"
        "void main(){\n"
        "  vec2 clip = vec2(aPos.x / uResolution.x * 2.0 - 1.0,\n"
        "                   1.0 - aPos.y / uResolution.y * 2.0);\n"
        "  gl_Position = vec4(clip, 0.0, 1.0);\n"
        "  vColor = aColor;\n"
        "}\n";
    const char* fragmentSource =
        "#version 300 es\n"
        "precision mediump float;\n"
        "in vec4 vColor;\n"
        "out vec4 fragColor;\n"
        "void main(){ fragColor = vColor; }\n";
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexSource);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    program_ = glCreateProgram();
    glAttachShader(program_, vs);
    glAttachShader(program_, fs);
    glLinkProgram(program_);
    glDeleteShader(vs);
    glDeleteShader(fs);
    uniformResolution_ = glGetUniformLocation(program_, "uResolution");
    glGenBuffers(1, &vbo_);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);
    if (zombies_.empty() && pickups_.empty()) reset();
    resize(width, height);
}

void Engine::resize(int width, int height) {
    width_ = std::max(width, 0);
    height_ = std::max(height, 0);
    if (width_ > 0 && height_ > 0) glViewport(0, 0, width_, height_);
}

void Engine::shutdown() { initialized_ = false; }

void Engine::reset() {
    player_ = {11.0F, 13.0F};
    facing_ = 1.0F;
    hp_ = 100.0F; hunger_ = 72.0F; thirst_ = 68.0F; fatigue_ = 40.0F;
    kills_ = 0; gameOver_ = false;
    attackCooldown_ = 0.0F; swingTimer_ = 0.0F; hurtTimer_ = 0.0F;
    timeMinutes_ = 14.0F * 60.0F + 25.0F;
    message_ = "Bertahan. Jelajahi. Bangun Kembali.";
    messageTimer_ = 4.0F;
    joyActive_ = false;
    rng_ = 987654321U;

    solids_.clear();
    solids_.push_back({4.0F, 4.0F, 5.0F, 4.0F});       // rumah
    solids_.push_back({17.2F, 17.4F, 2.6F, 1.2F});    // mobil
    solids_.push_back({2.6F, 2.6F, 0.25F, 11.0F});    // pagar barat
    solids_.push_back({2.6F, 2.6F, 11.4F, 0.25F});    // pagar utara
    solids_.push_back({13.75F, 2.6F, 0.25F, 6.0F});   // pagar timur atas
    solids_.push_back({13.75F, 10.2F, 0.25F, 3.4F});  // pagar timur bawah (celah gerbang)
    solids_.push_back({2.6F, 13.6F, 11.4F, 0.25F});   // pagar selatan

    trees_ = {{2.0F, 15.5F}, {15.5F, 5.0F}, {20.5F, 8.5F}, {7.5F, 21.5F},
              {22.0F, 21.0F}, {18.5F, 12.0F}, {5.0F, 10.5F}, {23.0F, 4.0F}};
    bananas_ = {{10.5F, 3.2F}, {12.2F, 5.2F}, {3.4F, 12.0F}, {16.0F, 20.5F}, {21.5F, 15.0F}};
    for (Vec2 t : trees_) solids_.push_back({t.x - 0.22F, t.y - 0.22F, 0.44F, 0.44F});
    for (Vec2 t : bananas_) solids_.push_back({t.x - 0.2F, t.y - 0.2F, 0.4F, 0.4F});

    zombies_.clear();
    const Vec2 spawns[] = {{16.0F, 10.0F}, {19.0F, 16.0F}, {8.0F, 18.0F}, {21.0F, 6.0F},
                           {5.0F, 20.0F}, {14.0F, 22.0F}, {23.0F, 12.0F}};
    for (int i = 0; i < 7; ++i) {
        Zombie z;
        z.pos = spawns[i];
        z.variant = i % 4;
        z.speed = 0.75F + rand01() * 0.35F;
        z.hp = (z.variant == 2) ? 55.0F : 30.0F;
        z.wanderAngle = rand01() * kPi * 2.0F;
        zombies_.push_back(z);
    }

    pickups_.clear();
    pickups_.push_back({{10.2F, 11.5F}, 0, false});
    pickups_.push_back({{12.8F, 12.4F}, 1, false});
    pickups_.push_back({{6.0F, 14.8F}, 1, false});
    pickups_.push_back({{15.8F, 14.2F}, 0, false});
    pickups_.push_back({{18.6F, 19.6F}, 2, false});
    pickups_.push_back({{4.2F, 17.8F}, 0, false});
    pickups_.push_back({{20.8F, 10.4F}, 1, false});
    pickups_.push_back({{9.4F, 22.6F}, 2, false});
}

bool Engine::collides(Vec2 pos, float radius) const {
    if (pos.x < radius || pos.y < radius || pos.x > kMapSize - radius || pos.y > kMapSize - radius) return true;
    for (const Solid& s : solids_) {
        if (pos.x + radius > s.x && pos.x - radius < s.x + s.w &&
            pos.y + radius > s.y && pos.y - radius < s.y + s.d) return true;
    }
    return false;
}

Vec2 Engine::tryMove(Vec2 pos, Vec2 delta, float radius) const {
    Vec2 next{pos.x + delta.x, pos.y};
    if (!collides(next, radius)) pos = next;
    next = {pos.x, pos.y + delta.y};
    if (!collides(next, radius)) pos = next;
    return pos;
}

void Engine::touch(int action, float x, float y) {
    if (width_ <= 0) return;
    if (action == 0) {
        if (x < width_ * 0.55F) {
            joyActive_ = true;
            joyOrigin_ = {x, y};
            joyCurrent_ = {x, y};
        }
    } else if (action == 1) {
        if (joyActive_) joyCurrent_ = {x, y};
    } else {
        joyActive_ = false;
    }
}

void Engine::setSprint(bool sprint) { sprint_ = sprint; }

void Engine::attack() {
    if (gameOver_ || attackCooldown_ > 0.0F) return;
    attackCooldown_ = 0.45F;
    swingTimer_ = 0.28F;
    fatigue_ = clampf(fatigue_ + 0.4F, 0.0F, 100.0F);
    for (Zombie& z : zombies_) {
        if (z.hp <= 0.0F) continue;
        Vec2 to{z.pos.x - player_.x, z.pos.y - player_.y};
        float dist = length(to);
        if (dist > 1.7F) continue;
        float screenDir = (to.x - to.y);
        if (dist > 0.45F && screenDir * facing_ < -0.25F) continue;
        z.hp -= 14.0F;
        z.hitTimer = 0.25F;
        Vec2 push = normalize(to);
        z.pos = tryMove(z.pos, {push.x * 0.55F, push.y * 0.55F}, 0.32F);
        if (z.hp <= 0.0F) {
            kills_++;
            message_ = "Infected tumbang. Tetap waspada.";
            messageTimer_ = 2.5F;
        }
    }
}

void Engine::update(float deltaSeconds) {
    if (!initialized_) return;
    float dt = clampf(deltaSeconds, 0.0F, 0.05F);
    if (messageTimer_ > 0.0F) messageTimer_ -= dt;
    if (attackCooldown_ > 0.0F) attackCooldown_ -= dt;
    if (swingTimer_ > 0.0F) swingTimer_ -= dt;
    if (hurtTimer_ > 0.0F) hurtTimer_ -= dt;
    if (gameOver_) { moving_ = false; return; }

    timeMinutes_ += dt * 0.5F;  // 1 menit game = 2 detik nyata
    if (timeMinutes_ >= 24.0F * 60.0F) timeMinutes_ -= 24.0F * 60.0F;
    hunger_ = clampf(hunger_ - dt * 0.035F, 0.0F, 100.0F);
    thirst_ = clampf(thirst_ - dt * 0.05F, 0.0F, 100.0F);
    fatigue_ = clampf(fatigue_ + dt * 0.025F, 0.0F, 100.0F);
    if (hunger_ <= 0.0F || thirst_ <= 0.0F) hp_ -= dt * 0.7F;
    else if (hunger_ > 35.0F && thirst_ > 35.0F && hp_ < 100.0F) hp_ = clampf(hp_ + dt * 0.25F, 0.0F, 100.0F);

    moving_ = false;
    if (joyActive_) {
        Vec2 drag{joyCurrent_.x - joyOrigin_.x, joyCurrent_.y - joyOrigin_.y};
        float dragLen = length(drag);
        if (dragLen > 14.0F) {
            Vec2 screenDir = normalize(drag);
            // invers proyeksi isometric: layar -> dunia
            Vec2 worldDir = normalize({screenDir.x * 0.5F + screenDir.y, screenDir.y - screenDir.x * 0.5F});
            float strength = clampf(dragLen / 95.0F, 0.0F, 1.0F);
            bool running = sprint_ || strength > 0.92F;
            float speed = (running ? 4.4F : 2.7F) * strength;
            if (fatigue_ > 92.0F) speed *= 0.65F;
            player_ = tryMove(player_, {worldDir.x * speed * dt, worldDir.y * speed * dt}, 0.32F);
            if (std::fabs(screenDir.x) > 0.15F) facing_ = screenDir.x > 0.0F ? 1.0F : -1.0F;
            walkPhase_ += dt * (running ? 13.0F : 9.0F);
            moving_ = true;
            if (running) fatigue_ = clampf(fatigue_ + dt * 0.55F, 0.0F, 100.0F);
        }
    }

    for (Zombie& z : zombies_) {
        if (z.hp <= 0.0F) continue;
        if (z.hitTimer > 0.0F) z.hitTimer -= dt;
        Vec2 to{player_.x - z.pos.x, player_.y - z.pos.y};
        float dist = length(to);
        Vec2 dir{0.0F, 0.0F};
        float speed = 0.0F;
        if (dist < 7.5F) {
            dir = normalize(to);
            speed = z.speed;
        } else {
            z.wanderTimer -= dt;
            if (z.wanderTimer <= 0.0F) {
                z.wanderTimer = 2.0F + rand01() * 3.0F;
                z.wanderAngle = rand01() * kPi * 2.0F;
            }
            dir = {std::cos(z.wanderAngle), std::sin(z.wanderAngle)};
            speed = z.speed * 0.35F;
        }
        if (dist > 0.55F) z.pos = tryMove(z.pos, {dir.x * speed * dt, dir.y * speed * dt}, 0.32F);
        if (dist < 0.75F && z.hitTimer <= 0.0F) {
            z.hitTimer = 0.9F;
            hp_ -= 6.0F;
            hurtTimer_ = 0.35F;
            message_ = "Kamu diserang infected!";
            messageTimer_ = 2.0F;
        }
    }

    for (Pickup& p : pickups_) {
        if (p.taken) continue;
        Vec2 to{p.pos.x - player_.x, p.pos.y - player_.y};
        if (length(to) > 0.65F) continue;
        p.taken = true;
        if (p.type == 0) { hunger_ = clampf(hunger_ + 32.0F, 0.0F, 100.0F); message_ = "Makanan kaleng: lapar berkurang."; }
        if (p.type == 1) { thirst_ = clampf(thirst_ + 36.0F, 0.0F, 100.0F); message_ = "Air minum: haus berkurang."; }
        if (p.type == 2) { hp_ = clampf(hp_ + 35.0F, 0.0F, 100.0F); message_ = "Medkit dipakai: HP pulih."; }
        messageTimer_ = 2.5F;
    }

    if (hp_ <= 0.0F) {
        hp_ = 0.0F;
        gameOver_ = true;
        message_ = "VYOKER tumbang di kampung. Ketuk ULANG untuk mencoba lagi.";
        messageTimer_ = 999.0F;
    }
}

std::string Engine::state() const {
    int alive = 0;
    for (const Zombie& z : zombies_) if (z.hp > 0.0F) alive++;
    int hour = static_cast<int>(timeMinutes_) / 60;
    int minute = static_cast<int>(timeMinutes_) % 60;
    char buffer[512];
    std::snprintf(buffer, sizeof(buffer), "%.0f|%.0f|%.0f|%.0f|%d|%d|%02d:%02d|%d|%s",
                  hp_, hunger_, thirst_, fatigue_, alive, kills_, hour, minute,
                  gameOver_ ? 1 : 0, messageTimer_ > 0.0F ? message_.c_str() : "");
    return buffer;
}

// ---------- rendering ----------
float Engine::tileW() const {
    if (width_ <= 0) return 96.0F;
    return static_cast<float>(width_) / 12.5F;
}

Vec2 Engine::iso(float wx, float wy, float wz) const {
    float tw = tileW();
    float th = tw * 0.5F;
    float px = (player_.x - player_.y) * tw * 0.5F;
    float py = (player_.x + player_.y) * th * 0.5F;
    return {width_ * 0.5F + (wx - wy) * tw * 0.5F - px,
            height_ * 0.54F + (wx + wy) * th * 0.5F - py - wz * th};
}

void Engine::pushVertex(float x, float y, Color c) {
    vertices_.push_back(x); vertices_.push_back(y);
    vertices_.push_back(c.r); vertices_.push_back(c.g); vertices_.push_back(c.b); vertices_.push_back(c.a);
}
void Engine::tri(float x1, float y1, float x2, float y2, float x3, float y3, Color c) {
    pushVertex(x1, y1, c); pushVertex(x2, y2, c); pushVertex(x3, y3, c);
}
void Engine::quad(float x, float y, float w, float h, Color c) {
    tri(x, y, x + w, y, x + w, y + h, c);
    tri(x, y, x + w, y + h, x, y + h, c);
}
void Engine::poly(const std::vector<Vec2>& pts, Color c) {
    if (pts.size() < 3) return;
    for (size_t i = 1; i + 1 < pts.size(); ++i)
        tri(pts[0].x, pts[0].y, pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y, c);
}
void Engine::ellipse(float cx, float cy, float rx, float ry, Color c) {
    std::vector<Vec2> pts;
    for (int i = 0; i < 20; ++i) {
        float a = static_cast<float>(i) / 20.0F * kPi * 2.0F;
        pts.push_back({cx + std::cos(a) * rx, cy + std::sin(a) * ry});
    }
    poly(pts, c);
}

void Engine::isoTile(float wx, float wy, Color c, float shrink) {
    float s = shrink;
    poly({iso(wx + s, wy + s), iso(wx + 1.0F - s, wy + s),
          iso(wx + 1.0F - s, wy + 1.0F - s), iso(wx + s, wy + 1.0F - s)}, c);
}

void Engine::isoBox(float wx, float wy, float w, float d, float height, Color top, Color left, Color right) {
    Vec2 b = iso(wx + w, wy);
    Vec2 c = iso(wx + w, wy + d); Vec2 e = iso(wx, wy + d);
    Vec2 a2 = iso(wx, wy, height); Vec2 b2 = iso(wx + w, wy, height);
    Vec2 c2 = iso(wx + w, wy + d, height); Vec2 e2 = iso(wx, wy + d, height);
    poly({e, c, c2, e2}, left);    // sisi depan-kiri (selatan)
    poly({b, c, c2, b2}, right);   // sisi depan-kanan (timur)
    poly({a2, b2, c2, e2}, top);
}

void Engine::drawGround() {
    for (int y = 0; y < static_cast<int>(kMapSize); ++y) {
        for (int x = 0; x < static_cast<int>(kMapSize); ++x) {
            Color c;
            bool checker = ((x + y) % 2) == 0;
            if (y >= 17 && y <= 19) {
                c = checker ? Color{0.23F, 0.23F, 0.24F} : Color{0.20F, 0.20F, 0.21F};  // jalan aspal
            } else if (y == 16 || y == 20) {
                c = checker ? Color{0.42F, 0.40F, 0.36F} : Color{0.38F, 0.36F, 0.32F};  // trotoar
            } else if (x >= 3 && x <= 13 && y >= 3 && y <= 13) {
                c = checker ? Color{0.36F, 0.33F, 0.26F} : Color{0.32F, 0.30F, 0.23F};  // halaman tanah
            } else {
                c = checker ? Color{0.16F, 0.26F, 0.13F} : Color{0.13F, 0.22F, 0.11F};  // rumput
            }
            isoTile(static_cast<float>(x), static_cast<float>(y), c, 0.015F);
            unsigned int hash = static_cast<unsigned int>(x * 73856093 ^ y * 19349663);
            if (hash % 5U == 0U) {
                Vec2 p = iso(x + 0.5F, y + 0.5F);
                float tw = tileW();
                ellipse(p.x, p.y, tw * 0.16F, tw * 0.055F, {0.0F, 0.0F, 0.0F, 0.16F});
            }
            if (hash % 7U == 0U && !(y >= 16 && y <= 20)) {
                Vec2 p = iso(x + 0.30F, y + 0.65F);
                float th2 = tileW() * 0.5F;
                for (int b = -1; b <= 1; ++b)
                    tri(p.x + b * th2 * 0.07F, p.y, p.x + b * th2 * 0.13F, p.y - th2 * 0.30F,
                        p.x + b * th2 * 0.07F + th2 * 0.06F, p.y, {0.22F, 0.42F, 0.17F});
            }
            if (y == 18 && x % 2 == 0) {
                Vec2 p = iso(x + 0.5F, y + 0.5F);
                float tw = tileW();
                poly({{p.x - tw * 0.22F, p.y - tw * 0.055F}, {p.x, p.y - tw * 0.11F},
                      {p.x + tw * 0.22F, p.y + tw * 0.055F}, {p.x, p.y + tw * 0.11F}},
                     {0.75F, 0.70F, 0.45F, 0.8F});
            }
        }
    }
}

void Engine::drawHouse() {
    // dinding
    isoBox(4.0F, 4.0F, 5.0F, 4.0F, 1.55F, {0.55F, 0.50F, 0.42F}, {0.62F, 0.57F, 0.48F}, {0.48F, 0.44F, 0.37F});
    // jendela sisi selatan & timur
    float th = tileW() * 0.5F;
    for (int i = 0; i < 3; ++i) {
        Vec2 p = iso(4.7F + i * 1.5F, 8.0F, 0.95F);
        poly({{p.x, p.y}, {p.x + th * 0.55F, p.y + th * 0.28F},
              {p.x + th * 0.55F, p.y + th * 0.85F}, {p.x, p.y + th * 0.57F}}, {0.10F, 0.13F, 0.15F});
    }
    Vec2 door = iso(8.15F, 8.0F, 1.05F);
    poly({{door.x, door.y}, {door.x + th * 0.5F, door.y + th * 0.25F},
          {door.x + th * 0.5F, door.y + th * 1.3F}, {door.x, door.y + th * 1.05F}}, {0.25F, 0.16F, 0.10F});
    // atap genteng merah: dua bidang miring ke bubungan
    Vec2 r1 = iso(3.7F, 6.0F, 2.45F), r2 = iso(9.3F, 6.0F, 2.45F);
    Vec2 e1 = iso(3.7F, 3.7F, 1.55F), e2 = iso(9.3F, 3.7F, 1.55F);
    Vec2 e3 = iso(9.3F, 8.3F, 1.55F), e4 = iso(3.7F, 8.3F, 1.55F);
    poly({e1, e2, r2, r1}, {0.42F, 0.18F, 0.12F});
    poly({e4, e3, r2, r1}, {0.55F, 0.24F, 0.16F});
    poly({e1, r1, e4}, {0.50F, 0.45F, 0.38F});
    poly({e2, e3, r2}, {0.40F, 0.36F, 0.30F});
    // garis genteng
    for (int i = 1; i < 6; ++i) {
        float t = static_cast<float>(i) / 6.0F;
        Vec2 a{r1.x + (e4.x - r1.x) * t, r1.y + (e4.y - r1.y) * t};
        Vec2 b{r2.x + (e3.x - r2.x) * t, r2.y + (e3.y - r2.y) * t};
        tri(a.x, a.y, b.x, b.y, b.x, b.y + 2.0F, {0.35F, 0.14F, 0.09F, 0.7F});
        tri(a.x, a.y, b.x, b.y + 2.0F, a.x, a.y + 2.0F, {0.35F, 0.14F, 0.09F, 0.7F});
    }
}

void Engine::drawTree(float wx, float wy, bool banana, float scale) {
    Vec2 base = iso(wx, wy);
    float th = tileW() * 0.5F * scale;
    ellipse(base.x, base.y, th * 0.55F, th * 0.18F, {0.0F, 0.0F, 0.0F, 0.30F});
    if (banana) {
        quad(base.x - th * 0.06F, base.y - th * 1.15F, th * 0.12F, th * 1.15F, {0.30F, 0.38F, 0.18F});
        for (int i = 0; i < 7; ++i) {
            float a = -2.6F + static_cast<float>(i) * 0.62F;
            Vec2 tip{base.x + std::cos(a) * th * 1.05F, base.y - th * 1.15F + std::sin(a) * th * 0.55F};
            Vec2 mid{base.x + std::cos(a) * th * 0.55F, base.y - th * 1.45F + std::sin(a) * th * 0.3F};
            tri(base.x, base.y - th * 1.15F, mid.x, mid.y, tip.x, tip.y,
                i % 2 ? Color{0.18F, 0.42F, 0.16F} : Color{0.23F, 0.50F, 0.19F});
        }
    } else {
        quad(base.x - th * 0.09F, base.y - th * 0.95F, th * 0.18F, th * 0.95F, {0.28F, 0.19F, 0.12F});
        ellipse(base.x, base.y - th * 1.55F, th * 0.85F, th * 0.75F, {0.13F, 0.30F, 0.12F});
        ellipse(base.x - th * 0.35F, base.y - th * 1.25F, th * 0.55F, th * 0.48F, {0.17F, 0.38F, 0.15F});
        ellipse(base.x + th * 0.32F, base.y - th * 1.85F, th * 0.52F, th * 0.46F, {0.20F, 0.44F, 0.17F});
    }
}

void Engine::drawCar() {
    isoBox(17.2F, 17.4F, 2.6F, 1.2F, 0.42F, {0.45F, 0.28F, 0.20F}, {0.40F, 0.24F, 0.17F}, {0.33F, 0.20F, 0.15F});
    isoBox(17.85F, 17.55F, 1.3F, 0.9F, 0.78F, {0.36F, 0.22F, 0.17F}, {0.16F, 0.20F, 0.22F}, {0.13F, 0.17F, 0.19F});
    float th = tileW() * 0.5F;
    const Vec2 wheels[] = {{17.65F, 18.6F}, {19.35F, 18.6F}};
    for (Vec2 w : wheels) {
        Vec2 p = iso(w.x, w.y);
        ellipse(p.x, p.y - th * 0.16F, th * 0.20F, th * 0.20F, {0.08F, 0.08F, 0.08F});
        ellipse(p.x, p.y - th * 0.16F, th * 0.09F, th * 0.09F, {0.45F, 0.42F, 0.38F});
    }
}

void Engine::drawPickup(const Pickup& p) {
    if (p.taken) return;
    Vec2 base = iso(p.pos.x, p.pos.y);
    float th = tileW() * 0.5F;
    ellipse(base.x, base.y, th * 0.34F, th * 0.12F, {0.0F, 0.0F, 0.0F, 0.35F});
    ellipse(base.x, base.y - th * 0.05F, th * 0.40F, th * 0.15F, {1.0F, 0.85F, 0.35F, 0.25F});
    if (p.type == 0) {  // kaleng
        quad(base.x - th * 0.14F, base.y - th * 0.42F, th * 0.28F, th * 0.38F, {0.72F, 0.45F, 0.20F});
        quad(base.x - th * 0.14F, base.y - th * 0.42F, th * 0.28F, th * 0.10F, {0.80F, 0.78F, 0.72F});
    } else if (p.type == 1) {  // botol air
        quad(base.x - th * 0.10F, base.y - th * 0.48F, th * 0.20F, th * 0.44F, {0.25F, 0.55F, 0.85F});
        quad(base.x - th * 0.05F, base.y - th * 0.60F, th * 0.10F, th * 0.13F, {0.15F, 0.35F, 0.65F});
    } else {  // medkit
        quad(base.x - th * 0.24F, base.y - th * 0.40F, th * 0.48F, th * 0.36F, {0.78F, 0.16F, 0.14F});
        quad(base.x - th * 0.05F, base.y - th * 0.34F, th * 0.10F, th * 0.24F, {0.95F, 0.95F, 0.92F});
        quad(base.x - th * 0.13F, base.y - th * 0.27F, th * 0.26F, th * 0.10F, {0.95F, 0.95F, 0.92F});
    }
}

void Engine::drawCharacter(Vec2 pos, bool zombie, int variant, float walkPhase, float facing, float swing) {
    Vec2 base = iso(pos.x, pos.y);
    float th = tileW() * 0.5F;
    float scale = (zombie && variant == 2) ? 1.22F : 1.0F;
    float h = th * 1.95F * scale;
    float bob = std::fabs(std::sin(walkPhase)) * th * 0.06F;
    float legSwing = std::sin(walkPhase) * th * 0.16F;
    ellipse(base.x, base.y, th * 0.42F * scale, th * 0.15F, {0.0F, 0.0F, 0.0F, 0.38F});

    Color skin = zombie ? Color{0.55F, 0.58F, 0.42F} : Color{0.76F, 0.56F, 0.40F};
    Color top = zombie ? (variant == 1 ? Color{0.55F, 0.36F, 0.34F} : Color{0.48F, 0.44F, 0.36F})
                       : Color{0.20F, 0.23F, 0.18F};
    Color pants = zombie ? Color{0.30F, 0.28F, 0.24F} : Color{0.18F, 0.26F, 0.42F};
    if (zombie && variant == 3) top = {0.62F, 0.55F, 0.48F};

    float hipY = base.y - h * 0.48F - bob;
    // kaki
    quad(base.x - th * 0.17F * scale + legSwing, hipY, th * 0.15F * scale, h * 0.48F, pants);
    quad(base.x + th * 0.03F * scale - legSwing, hipY, th * 0.15F * scale, h * 0.48F, shade(pants, 0.85F));
    // sepatu
    quad(base.x - th * 0.19F * scale + legSwing, base.y - th * 0.10F, th * 0.20F * scale, th * 0.10F, {0.32F, 0.22F, 0.14F});
    quad(base.x + th * 0.01F * scale - legSwing, base.y - th * 0.10F, th * 0.20F * scale, th * 0.10F, {0.28F, 0.19F, 0.12F});
    // ransel (di belakang, berlawanan arah hadap)
    if (!zombie) {
        quad(base.x - facing * th * 0.34F - th * 0.13F, hipY - h * 0.38F, th * 0.26F, h * 0.40F, {0.34F, 0.36F, 0.22F});
        quad(base.x - facing * th * 0.34F - th * 0.13F, hipY - h * 0.44F, th * 0.26F, th * 0.12F, {0.28F, 0.30F, 0.19F});
    }
    // torso (trapezoid bahu lebar)
    poly({{base.x - th * 0.27F * scale, hipY - h * 0.36F},
          {base.x + th * 0.27F * scale, hipY - h * 0.36F},
          {base.x + th * 0.21F * scale, hipY + h * 0.02F},
          {base.x - th * 0.21F * scale, hipY + h * 0.02F}}, top);
    if (!zombie) quad(base.x - th * 0.07F, hipY - h * 0.36F, th * 0.14F, h * 0.30F, {0.55F, 0.24F, 0.16F});  // kaos rust
    if (zombie) quad(base.x - th * 0.12F * scale, hipY - h * 0.28F, th * 0.24F * scale, h * 0.16F, {0.45F, 0.10F, 0.08F, 0.85F});  // darah
    // lengan
    float armSwing = zombie ? th * 0.30F : -legSwing * 0.7F;
    float swingLift = swing > 0.0F ? (0.28F - swing) / 0.28F : 0.0F;
    quad(base.x - th * 0.34F * scale, hipY - h * 0.34F + armSwing * 0.3F, th * 0.12F * scale, h * 0.34F, shade(top, 0.9F));
    float handX = base.x + facing * th * (0.30F + swingLift * 0.35F) * scale;
    float handY = hipY - h * (0.08F + swingLift * 0.30F);
    quad(std::min(base.x + th * 0.22F * scale, handX), hipY - h * 0.34F,
         std::fabs(handX - (base.x + th * 0.22F * scale)) + th * 0.10F, th * 0.11F * scale, shade(top, 0.95F));
    ellipse(handX, handY + th * 0.05F, th * 0.08F * scale, th * 0.08F * scale, skin);
    if (!zombie && swing > 0.0F) {  // linggis saat menyerang
        tri(handX, handY, handX + facing * th * 0.55F, handY - th * 0.28F,
            handX + facing * th * 0.58F, handY - th * 0.18F, {0.55F, 0.50F, 0.45F});
    }
    // kepala + rambut
    float headY = hipY - h * 0.36F - th * 0.34F * scale;
    ellipse(base.x, headY + th * 0.17F * scale, th * 0.20F * scale, th * 0.23F * scale, skin);
    ellipse(base.x - facing * th * 0.02F, headY + th * 0.05F * scale, th * 0.18F * scale, th * 0.13F * scale,
            zombie ? Color{0.16F, 0.14F, 0.11F} : Color{0.07F, 0.07F, 0.08F});
    if (hurtTimer_ > 0.0F && !zombie)
        ellipse(base.x, base.y - h * 0.55F, th * 0.55F, th * 0.75F, {0.85F, 0.15F, 0.10F, 0.22F});
}

void Engine::drawHud() {
    float w = static_cast<float>(width_);
    float h = static_cast<float>(height_);
    // kegelapan malam
    float hour = timeMinutes_ / 60.0F;
    float dark = 0.0F;
    if (hour >= 18.0F) dark = clampf((hour - 18.0F) / 2.0F, 0.0F, 1.0F) * 0.45F;
    if (hour < 5.5F) dark = 0.45F;
    if (hour >= 5.5F && hour < 7.0F) dark = (7.0F - hour) / 1.5F * 0.45F;
    if (dark > 0.01F) quad(0, 0, w, h, {0.03F, 0.05F, 0.10F, dark});
    if (hurtTimer_ > 0.0F) quad(0, 0, w, h, {0.70F, 0.08F, 0.05F, hurtTimer_ * 0.35F});

    // minimap berlian kanan atas
    float mx = w - 118.0F, my = 104.0F, mr = 82.0F;
    poly({{mx, my - mr}, {mx + mr, my}, {mx, my + mr}, {mx - mr, my}}, {0.05F, 0.08F, 0.06F, 0.78F});
    poly({{mx, my - mr}, {mx + mr, my}, {mx, my + mr}, {mx - mr, my}}, {0.05F, 0.08F, 0.06F, 0.0F});
    auto mapDot = [&](Vec2 p, Color c, float r) {
        float nx = (p.x - p.y) / kMapSize;
        float ny = (p.x + p.y) / (2.0F * kMapSize) - 0.5F;
        ellipse(mx + nx * mr * 1.35F, my + ny * mr * 1.35F, r, r, c);
    };
    mapDot({6.5F, 6.0F}, {0.75F, 0.55F, 0.35F}, 5.0F);
    for (const Pickup& p : pickups_) if (!p.taken) mapDot(p.pos, {1.0F, 0.85F, 0.35F}, 3.0F);
    for (const Zombie& z : zombies_) if (z.hp > 0.0F) mapDot(z.pos, {0.90F, 0.20F, 0.15F}, 4.0F);
    mapDot(player_, {0.45F, 1.0F, 0.45F}, 5.5F);

    // joystick
    if (joyActive_) {
        ellipse(joyOrigin_.x, joyOrigin_.y, 78.0F, 78.0F, {1.0F, 1.0F, 1.0F, 0.10F});
        ellipse(joyOrigin_.x, joyOrigin_.y, 78.0F, 78.0F, {1.0F, 1.0F, 1.0F, 0.0F});
        Vec2 drag{joyCurrent_.x - joyOrigin_.x, joyCurrent_.y - joyOrigin_.y};
        float len = length(drag);
        Vec2 knob = joyCurrent_;
        if (len > 78.0F) knob = {joyOrigin_.x + drag.x / len * 78.0F, joyOrigin_.y + drag.y / len * 78.0F};
        ellipse(knob.x, knob.y, 34.0F, 34.0F, {1.0F, 1.0F, 1.0F, 0.28F});
    }
    if (gameOver_) quad(0, 0, w, h, {0.25F, 0.02F, 0.02F, 0.45F});
}

void Engine::render() {
    if (!initialized_ || width_ <= 0 || height_ <= 0) return;
    vertices_.clear();
    vertices_.reserve(60000);

    drawGround();

    struct Drawable { float depth; std::function<void()> draw; };
    std::vector<Drawable> items;
    items.push_back({12.0F, [this] { drawHouse(); }});
    // pagar keliling halaman
    items.push_back({2.85F + 8.0F, [this] {
        isoBox(2.6F, 2.6F, 0.25F, 11.0F, 0.55F, {0.45F, 0.43F, 0.38F}, {0.52F, 0.50F, 0.44F}, {0.40F, 0.38F, 0.33F});
        isoBox(2.6F, 2.6F, 11.4F, 0.25F, 0.55F, {0.45F, 0.43F, 0.38F}, {0.52F, 0.50F, 0.44F}, {0.40F, 0.38F, 0.33F});
    }});
    items.push_back({13.9F + 11.0F, [this] {
        isoBox(13.75F, 2.6F, 0.25F, 6.0F, 0.55F, {0.45F, 0.43F, 0.38F}, {0.52F, 0.50F, 0.44F}, {0.40F, 0.38F, 0.33F});
        isoBox(13.75F, 10.2F, 0.25F, 3.4F, 0.55F, {0.45F, 0.43F, 0.38F}, {0.52F, 0.50F, 0.44F}, {0.40F, 0.38F, 0.33F});
        isoBox(2.6F, 13.6F, 11.4F, 0.25F, 0.55F, {0.45F, 0.43F, 0.38F}, {0.52F, 0.50F, 0.44F}, {0.40F, 0.38F, 0.33F});
    }});
    items.push_back({19.8F, [this] { drawCar(); }});
    for (Vec2 t : trees_) items.push_back({t.x + t.y, [this, t] { drawTree(t.x, t.y, false, 1.15F); }});
    for (Vec2 t : bananas_) items.push_back({t.x + t.y, [this, t] { drawTree(t.x, t.y, true, 1.0F); }});
    for (const Pickup& p : pickups_)
        if (!p.taken) items.push_back({p.pos.x + p.pos.y - 0.01F, [this, p] { drawPickup(p); }});
    for (const Zombie& z : zombies_) {
        if (z.hp <= 0.0F) continue;
        float phase = walkPhase_ * 0.7F + z.pos.x * 2.0F + z.pos.y;
        float face = (player_.x - player_.y) >= (z.pos.x - z.pos.y) ? 1.0F : -1.0F;
        items.push_back({z.pos.x + z.pos.y, [this, z, phase, face] {
            drawCharacter(z.pos, true, z.variant, phase, face, 0.0F);
            if (z.hp < 30.0F) {
                Vec2 base = iso(z.pos.x, z.pos.y);
                float th = tileW() * 0.5F;
                float maxHp = z.variant == 2 ? 55.0F : 30.0F;
                quad(base.x - th * 0.35F, base.y - th * 2.05F, th * 0.70F, 5.0F, {0.1F, 0.1F, 0.1F, 0.7F});
                quad(base.x - th * 0.35F, base.y - th * 2.05F, th * 0.70F * clampf(z.hp / maxHp, 0.0F, 1.0F), 5.0F, {0.85F, 0.20F, 0.15F});
            }
        }});
    }
    items.push_back({player_.x + player_.y, [this] {
        drawCharacter(player_, false, 0, moving_ ? walkPhase_ : 0.0F, facing_, swingTimer_);
    }});
    std::sort(items.begin(), items.end(), [](const Drawable& a, const Drawable& b) { return a.depth < b.depth; });
    for (auto& item : items) item.draw();

    drawHud();

    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(program_);
    glUniform2f(uniformResolution_, static_cast<float>(width_), static_cast<float>(height_));
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, static_cast<long>(vertices_.size() * sizeof(float)),
                 vertices_.data(), GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 6 * static_cast<int>(sizeof(float)), nullptr);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 6 * static_cast<int>(sizeof(float)),
                          reinterpret_cast<void*>(2 * sizeof(float)));
    glDrawArrays(GL_TRIANGLES, 0, static_cast<int>(vertices_.size() / 6));
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
}

}  // namespace afterline
