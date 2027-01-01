#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace afterline {

struct Vec2 { float x = 0.0F; float y = 0.0F; };
struct Color { float r, g, b, a = 1.0F; };
struct Solid { float x, y, w, d; };
struct Zombie {
    Vec2 pos; float hp = 30.0F; float speed = 0.9F; int variant = 0;
    float hitTimer = 0.0F; float wanderAngle = 0.0F; float wanderTimer = 0.0F;
};
struct Pickup { Vec2 pos; int type = 0; bool taken = false; };  // 0 makanan, 1 air, 2 medkit
struct SpriteRect { float u0, v0, u1, v1, aspect; };  // aspect = lebar/tinggi sprite

class Engine {
public:
    void initialize(int width, int height);
    // Piksel ARGB dari Bitmap Kotlin; disimpan agar bisa diunggah ulang saat konteks GL dibuat lagi.
    void setAtlas(const uint32_t* argbPixels, int width, int height);
    void resize(int width, int height);
    void update(float deltaSeconds);
    void render();
    void shutdown();
    void touch(int action, float x, float y);  // 0 down, 1 move, 2 up/cancel
    void attack();
    void setSprint(bool sprint);
    void reset();
    std::string state() const;

private:
    void pushVertex(float x, float y, Color c);
    void tri(float x1, float y1, float x2, float y2, float x3, float y3, Color c);
    void quad(float x, float y, float w, float h, Color c);
    void poly(const std::vector<Vec2>& pts, Color c);
    void ellipse(float cx, float cy, float rx, float ry, Color c);
    Vec2 iso(float wx, float wy, float wz = 0.0F) const;
    float tileW() const;
    void isoTile(float wx, float wy, Color c, float shrink = 0.0F);
    void isoBox(float wx, float wy, float w, float d, float height, Color top, Color left, Color right);
    void drawGround();
    void drawHouse();
    void drawTree(float wx, float wy, bool banana, float scale);
    void drawCar();
    void drawPickup(const Pickup& p);
    void drawCharacter(Vec2 pos, bool zombie, int variant, float walkPhase, float facing, float swing);
    void pushVertexUv(float x, float y, Color c, float u, float v);
    // Gambar sprite dengan titik bawah-tengah di base, tinggi heightPx piksel layar.
    void drawSprite(Vec2 base, float heightPx, const SpriteRect& rect, bool flip, Color tint);
    void drawCharacterSprite(Vec2 pos, bool zombie, int variant, float walkPhase, Vec2 screenDir, float swing, bool hitFlash);
    void uploadAtlas();
    void drawHud();
    bool collides(Vec2 pos, float radius) const;
    Vec2 tryMove(Vec2 pos, Vec2 delta, float radius) const;
    float rand01();

    bool initialized_ = false;
    int width_ = 0;
    int height_ = 0;
    unsigned int program_ = 0;
    unsigned int vbo_ = 0;
    int uniformResolution_ = -1;
    unsigned int atlasTexture_ = 0;
    bool atlasReady_ = false;
    std::vector<uint32_t> atlasPixels_;
    int atlasWidth_ = 0;
    int atlasHeight_ = 0;
    Vec2 moveDir_{0.0F, 1.0F};  // arah gerak pemain di ruang layar
    std::vector<float> vertices_;

    static constexpr float kMapSize = 26.0F;
    Vec2 player_{11.0F, 13.0F};
    float facing_ = 1.0F;
    float walkPhase_ = 0.0F;
    bool moving_ = false;
    bool sprint_ = false;
    float hp_ = 100.0F;
    float hunger_ = 72.0F;
    float thirst_ = 68.0F;
    float fatigue_ = 40.0F;
    float attackCooldown_ = 0.0F;
    float swingTimer_ = 0.0F;
    float hurtTimer_ = 0.0F;
    int kills_ = 0;
    bool gameOver_ = false;
    float timeMinutes_ = 14.0F * 60.0F + 25.0F;
    std::string message_;
    float messageTimer_ = 0.0F;
    unsigned int rng_ = 123456789U;

    bool joyActive_ = false;
    Vec2 joyOrigin_{};
    Vec2 joyCurrent_{};
    std::vector<Zombie> zombies_;
    std::vector<Pickup> pickups_;
    std::vector<Solid> solids_;
    std::vector<Vec2> trees_;
    std::vector<Vec2> bananas_;
};

}  // namespace afterline
