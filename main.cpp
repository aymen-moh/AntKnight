#include <raylib.h>
#include <iostream>
#include <string>
#include <vector>
#include <raymath.h>
#include "reasings.h"

enum E_state {
    eidle,
    eshooting
};
struct Particle{
    int type;
    float lifespan;
    std::string text;
    Vector2 pos;
    float size;
    float timer;
    
};
struct Arrow  {
    Vector2 pos;
    Vector2 vel;
    bool is_enemy;
};
struct block{
    Rectangle rect;
}; 
struct Bows {
    Texture2D bowt;
    int cost;
    int damage;
    const char* properties;
    const char* name;
    bool owned;
    int id;
    Rectangle shop;

};
struct anima{
    int frames;
    float speed;
    float elapsed = 0;
    float current_anim;

    Rectangle anim(Texture2D sheet){
    
    Texture2D frame = sheet;
    float ft = GetFrameTime();
    float frame_width = (float)sheet.width / frames;
    elapsed += ft;
    if(elapsed >= speed) {
        current_anim++;
        if (current_anim > frames - 1) current_anim = 0;
        
        elapsed = 0;
    }
    return {current_anim * frame_width  , 0.0f, frame_width, sheet.height};
}
    
};
struct Enemy {
    Rectangle pos;
    int hp;
    float damage;
    bool is_archer;
    float firing_rate;
    E_state state = eidle;
    float timer = 0.0f;
    anima ani = {3, 0.3};
};

struct Player{
    Rectangle player;
    float speed = 240;
    float jump_vel = 800;
    float y_vel;
    float gravity = 60;
    int hp = 100;
};
Player player;


std::vector<block> lvl1{
    {0, 500, 960, 540},
    {900, 430, 60, 20}
};
///////////////////////////////
std::vector<Enemy> enemies;
std::vector<Particle> particles;
std::vector<Arrow> arrows;



/////////////////////////////// Textures
Texture2D bg_sp_sheet;
Texture2D play_button;
Texture2D bg_lvl;
Texture2D plate_button;
Texture2D plate_button_h;
Texture2D next_button;
Texture2D next_button_h;
Texture2D death_screen;
Texture2D play_button_h;
Texture2D quit_button;
Texture2D quit_button_h;
Texture2D menu_button;
Texture2D menu_button_h;
Texture2D restart_button;
Texture2D restart_button_h;
Texture2D lvlbg_texture;
Texture2D logo;

Texture2D arrow;
Texture2D heart;
Texture2D enemy;
Texture2D player_idle;
Texture2D player_aiming;
Texture2D enemy_projectile_1;
Texture2D win_screen;
Texture2D shop_button;
Texture2D shop_button_h;
Texture2D shop_bg;
Font super_joyful;



///////////////////////////////
Texture2D bow;
Texture2D bowA;
Texture2D bowB;
Texture2D bowC;
Texture2D bowD;
///////////////////////////////
Texture2D bow1;
std::vector<Bows> bows{
    {bow, 0, 35, "Your default weapon.", "Basic Bow", true, 0, {50, 50, 96, 96}},
    {bow1, 100, 35, "Default attack:\n  Shoots a regular arrow.\nCharged attack:\n  Shoots a regular arrow\n  dealing 200% damage.", "Golden Bow", true, 1,{210, 50, 96, 96}},
};      

/////////////////////////////// COLORS
const Color TRANSPARENT_WHITE = {255, 255, 255, 25};
const Color SDR = {230, 0, 0, 255};
const Color NRR = {255, 0, 0, 255};
const Color VDR = {100, 0, 0, 255};
const Color transparent_black = {0,0,0, 150};
const Color top_h = {155, 173, 183, 255};
const Color bottom_h = {40, 40, 40, 255};
const Color EXTRA_DARK_BLUE = {24 , 34, 82, 255};
/////////////////////////////// Booleans
bool quit = false;
bool dragging = false;
bool can_drag = false;
bool bow1_loaded = false;
bool debug = false;
bool drag1 = false;
//////////////////////////////// floats
float y_vel = 0;
float distance = 0;
float angle;
float arrow_speed;
float ft;
float difficulty = 22/7;
int enemies_to_win = 0;
Vector2 anchor_point = {0.0f, 0.0f};
Vector2 p_center;
Vector2 joystick;
Vector2 mp;
int balance;
int current_bow = 0;
int bow_power = 0;
int entities = 0;
int enemies_killed = 0;
//Color pulse_white(float pulse_time){
//    float timer = 0;
//    timer += ft;
//    EaseCubicIn(elapsed, start, end - start, time);
//   static float x = EaseCubicIn(timer, 0, 254)
//  Color c = {x, x, x, 255};
//    return ;
//} 
bool DrawHTexturePro(Texture2D texture1, Texture2D texture2, Rectangle src, Rectangle dest, anima* anim, Vector2 origin = {0, 0}, float rotation = 0.0f, Color color = WHITE){

    Vector2 mp = GetMousePosition();
    bool hovering = CheckCollisionPointRec(mp, dest);
    DrawTexturePro(hovering ? texture2 : texture1, anim->anim(hovering ? texture2 : texture1), dest, origin, rotation, color);
    if(hovering and IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return true;
    else return false;
}
//void DrawOutlinedText(const char* text, int posX, int posY, int font_size, Color text_c, int outline_thick, Color outline = BLACK){
//    DrawText(text, posX - outline_thick, posY - outline_thick, font_size + outline_thick, outline);                                             <---- My Version
//    DrawText(text, posX, posY, font_size, text_c);
//}

void DrawOutlinedText(const char* text, int posX, int posY, int font_size, Color text_c, int outline_thick, Color outline = BLACK) {
    for (int oy = -outline_thick; oy <= outline_thick; oy++) {
        for (int ox = -outline_thick; ox <= outline_thick; ox++) {
            if (ox == 0 && oy == 0) continue;                                                                   //ai's version sorry i had to use it
            DrawText(text, posX + ox, posY + oy, font_size, outline);
        }
    }
    DrawText(text, posX, posY, font_size, text_c);
}
void spawn_enemies(int difficulty, int player_damage, int player_health){
    float spawn_rate = 9 - difficulty;
    static bool spawned = false;
    int mobcap = difficulty * 4;
    static float timer = 0;
    timer += ft;
    if(timer > spawn_rate + GetRandomValue(2, 5)){
        timer = 0;
        spawned = false;
    }
    int mobs = enemies.size(); 
    if (!spawned and mobs <= mobcap){
        Rectangle enemyr = {(float)GetRandomValue(300, 900), (float)GetRandomValue(50, 430), 48.0f, 72.0f};
        enemies.push_back({enemyr, 70, 33, true, 10.0f - difficulty});
        spawned = true;
        
    }
}

void enemy_processes(){

    for(int i = (int)enemies.size() -1; i >= 0 ; i--){
        enemies[i].timer += ft;
        enemies[i].state = enemies[i].timer >= enemies[i].firing_rate ? eshooting : eidle;
        Vector2 e_center = {enemies[i].pos.x + enemies[i].pos.width/ 2.0f, enemies[i].pos.y + enemies[i].pos.height/ 2.0f}; 
        switch(enemies[i].state){
            case eidle: {
                DrawTexturePro(enemy, {0, 0, 96, 128}, enemies[i].pos, {0, 0}, 0, WHITE);
                break;
            }
            case eshooting: {
                DrawTexturePro(enemy, enemies[i].ani.anim(enemy), enemies[i].pos, {0, 0}, 0, WHITE);
                if (enemies[i].timer > enemies[i].firing_rate + 0.9){
                    float miss = (float)GetRandomValue(-15 + difficulty * 3, 15 - difficulty * 3) * DEG2RAD;
                    Vector2 dir = Vector2Normalize(Vector2Subtract(p_center, e_center)); 
                    dir = Vector2Rotate(dir, miss);
                    Vector2 vel = Vector2Scale(dir, 800.0f);
                    
                    vel.y -= 250.0f;
                    arrows.push_back({e_center, vel, true});
                    enemies[i].state = eidle;
                    enemies[i].ani.current_anim = 0;
                    enemies[i].ani.elapsed = 0.0f;
                    enemies[i].timer = 0.0f;
                    
                }
                break;
            }
        }
    }
}             

void arrow_physics() {
    
    float gravity = 600.0f;
    for (int i = (int)arrows.size() - 1; i >= 0; i--){
        arrows[i].vel.y += gravity * ft; 
        if(debug) DrawRectangleLines(arrows[i].pos.x + 8, arrows[i].pos.y - 8, 16, 16, RED);
        entities += 1;
        arrows[i].pos = Vector2Add(arrows[i].pos, Vector2Scale(arrows[i].vel, ft));
        float arrow_rotation = atan2f(arrows[i].vel.y, arrows[i].vel.x) * RAD2DEG + 50;
        Texture2D current_arrow = arrows[i].is_enemy ? enemy_projectile_1 : arrow;
        if(!arrows[i].is_enemy){
            DrawTexturePro(arrow, {0,0,16,16}, {arrows[i].pos.x, arrows[i].pos.y, 48, 48}, {24, 24}, arrow_rotation, WHITE);
            bool hit = false;
            for (int j = (int)enemies.size() - 1; j >= 0; j--){
                int x = -35;
                if(CheckCollisionRecs({arrows[i].pos.x - 8, arrows[i].pos.y - 8, 16, 16}, enemies[j].pos)){
                particles.push_back({1, 0.4, std::to_string(-35), {enemies[j].pos.x + GetRandomValue(-40, 40), enemies[j].pos.y + GetRandomValue(- 40,  40)}, 16});
                enemies[j].hp -= 35; // prolly gonna unhard-code this one
                if(enemies[j].hp <= 0) {enemies.erase(enemies.begin() + j); enemies_killed++;};
                arrows.erase(arrows.begin() + i);
                hit = true;
                break;
                }
            }
            if (hit) continue;
        }
        if(arrows[i].is_enemy){
            DrawTexturePro(enemy_projectile_1, {0,0,32,32}, {arrows[i].pos.x, arrows[i].pos.y, 20, 20}, {24, 24}, arrow_rotation, WHITE);
            if (CheckCollisionRecs({arrows[i].pos.x - 8, arrows[i].pos.y - 8, 16, 16}, player.player)){
                player.hp -= 22;
                particles.push_back({1, 0.4, std::to_string(-22), {player.player.x, player.player.y}, 16});
                arrows.erase(arrows.begin() + i);
                continue;
            }
        }

        if (arrows[i].pos.y > 548 or arrows[i].pos.x > 1008) {
             arrows.erase(arrows.begin() + i);entities -= 1;}
        
    }
}



Rectangle c_rec(int width, int height){return {(960 - width) /2, (540 - height) / 2, width, height};}
struct move {
    float start, end, time, elapsation;
    float elapsed = 0;
    bool playing = true;
    
    float update(){
        if(playing){
            elapsed += GetFrameTime();
            elapsed = Clamp(elapsed, 0, time);
            
        }
        float t = elapsed / time;
        if (elapsation == 0) return EaseLinearNone(elapsed, start, end - start, time);
        if (elapsation == 1) return EaseBackIn(elapsed, start, end - start, time);
        if (elapsation == 2) return EaseBackOut(elapsed, start, end - start, time);
        if (elapsation == 3) return EaseBackInOut(elapsed, start, end - start, time);
        if (elapsation == 4) return EaseLinearIn(elapsed, start, end - start, time);
        if (elapsation == 5) return EaseLinearOut(elapsed, start, end - start, time);
        if (elapsation == 6) return EaseLinearInOut(elapsed, start, end - start, time);
        if (elapsation == 7) return EaseCircIn(elapsed, start, end - start, time);
        if (elapsation == 8) return EaseCircOut(elapsed, start, end - start, time);
        if (elapsation == 9) return EaseCircInOut(elapsed, start, end - start, time);
        if (elapsation == 10) return EaseBounceIn(elapsed, start, end - start, time);
        if (elapsation == 11) return EaseBounceInOut(elapsed, start, end - start, time);
        if (elapsation == 12) return EaseBounceOut(elapsed, start, end - start, time);
        if (elapsation == 13) return EaseQuadIn(elapsed, start, end - start, time);
        if (elapsation == 14) return EaseQuadInOut(elapsed, start, end - start, time);
        if (elapsation == 15) return EaseQuadOut(elapsed, start, end - start, time);
        if (elapsation == 16) return EaseCubicIn(elapsed, start, end - start, time);
        if (elapsation == 17) return EaseCubicInOut(elapsed, start, end - start, time);
        if (elapsation == 18) return EaseCubicOut(elapsed, start, end - start, time);
        if (elapsation == 19) return EaseElasticIn(elapsed, start, end - start, time);
        if (elapsation == 20) return EaseElasticInOut(elapsed, start, end - start, time);
        if (elapsation == 21) return EaseElasticInOut(elapsed, start, end - start, time);
        if (elapsation == 22) return EaseExpoIn(elapsed, start, end - start, time);
        if (elapsation == 23) return EaseExpoInOut(elapsed, start, end - start, time);
        if (elapsation == 24) return EaseExpoOut(elapsed, start, end - start, time);
        if (elapsation == 25) return EaseSineIn(elapsed, start, end - start, time);
        if (elapsation == 25) return EaseSineInOut(elapsed, start, end - start, time);
        if (elapsation == 26) return EaseSineOut(elapsed, start, end - start, time);

    }
};


///////////////////////////////
enum PlayerState{
    idle,
    aiming,
    JUST_SHOT,
    
};
PlayerState player_state;
enum Gamestate{
    main_menu, 
    game,
    restart,
    die,
    win,
    shop
};
Gamestate gameState;

Rectangle next_frame(Texture2D sheet, int frames){
    return {(float)sheet.width / frames, 0, sheet.width / frames, sheet.height};
}

bool hovered(Vector2 mouse, Rectangle rect){
    if (CheckCollisionPointRec(mouse, rect)) return true;
    else return false;
}

void move_player(Player& player){
    static anima player_idle_anima = {4, 0.2};
    float ft = GetFrameTime();
    static bool direction = false;
    if(y_vel == 0) if(IsKeyPressed(KEY_SPACE)) y_vel = player.jump_vel * ft;
    player.player.y -= y_vel;

    if(!CheckCollisionRecs(player.player, {0, 510, 960, 40})) y_vel -= player.gravity * ft;
    else y_vel = 0;
    
     DrawRectangle(0, 500, 960, 40, GREEN);
    DrawRectangle(0, 510, 960, 40, LIME);
    
    switch(player_state){
        case idle: {
            DrawTexturePro(player_idle, player_idle_anima.anim(player_idle), player.player, {0, 0}, 0, WHITE);
            break;
        }
        case aiming:  {
            float power = distance;
            
            DrawTexturePro(player_aiming, {0, 0, 16, 16}, player.player, {0, 0}, 0, WHITE);
            
            Vector2 aim = Vector2Subtract(anchor_point, joystick);
            angle = Vector2Angle({1, 0}, aim);
            angle = angle * RAD2DEG + 50;
            angle = Clamp(angle, -30, 90);
            bow_power =  power < 12.5 ? 1 : power < 25 ? 2 : power < 37.5 ? 3 : power < 59 ? 4 : 0 ;
            Texture2D current_bow = power < 12.5 ? bowA : power < 25 ? bowB : power < 37.5 ? bowC : power < 59 ? bowD : bow;
            DrawTexturePro(current_bow, {0, 0, 32, 32}, {p_center.x, p_center.y - 20, 48, 48}, {1, 16}, angle, WHITE);
            Vector2 arrow_pull = bow_power == 4 ? Vector2{1, 16} : bow_power == 3 ? Vector2{-3, 20} : bow_power == 2 ? Vector2{-6, 24} : bow_power == 1 ? Vector2{-8, 26} : Vector2{0, 0};
            DrawTexturePro(arrow, {0, 0, 16, 16}, {p_center.x, p_center.y - 20, 48, 48}, arrow_pull, angle, WHITE);
            
            break;
        }
        case JUST_SHOT: {
            DrawTexturePro(player_idle, player_idle_anima.anim(player_idle), player.player, {0, 0}, 0, WHITE);
            if (distance > 3.0f) {
                Vector2 dir = Vector2Normalize(Vector2Subtract(anchor_point, joystick));
                dir.x = Clamp(dir.x, 0.17f, 1.0f);
                dir.y = Clamp(dir.y, -0.98f, 0.64f);
                dir = Vector2Normalize(dir);
                if(distance > 50) distance = 50;
                arrow_speed = distance * 21.0f;
                Vector2 scaled = Vector2Scale(dir, arrow_speed);
                arrows.push_back({{p_center.x, p_center.y + 6}, scaled, false});
            }
            
            player_state = idle;

            break; 
        }
    }
}

void draw_joystickk(Vector2 Position){
    Vector2 mp = GetMousePosition();
    Vector2 md = GetMouseDelta();
    
    static bool knob_can_move;
    static bool drag = false;
    drag1 = drag;
    static bool knob_released = false;
    float new_knob_distance = Vector2Distance(mp, Position);
    
    static Vector2 knob = Position;
    Color c002 = {60, 60, 60, 25};
    Color c001 = {40, 40, 40, 40};
    move mknobx = {knob.x, Position.x, 0.03};
    move mknoby = {knob.y, Position.y, 0.03};
    Vector2 offset = knob - Position;
    Vector2 p_center = {player.player.x + player.player.width / 2, player.player.y + player.player.height / 2};
    //DrawCircleV(Position, 50, c001);
    //DrawCircleV({knob.x, knob.y}, 18, c002);
    //DrawCircleV(Position - (knob - Position), 5, MAGENTA);
    //DrawCircleV(p_center + offset, 5, MAGENTA);
    
    
    if(IsMouseButtonDown(MOUSE_BUTTON_LEFT) and CheckCollisionPointCircle(mp, knob, 18) and !drag1){
        if (distance < 50) knob = mp;
        drag = true;
    };
    if(drag){
        if(IsMouseButtonDown(MOUSE_BUTTON_LEFT)){
            distance = Vector2Distance(knob + md, Position);
            player_state = aiming;
            if(distance < 50){
                knob += md;
            }
           
            else{
                knob_can_move = true;
            }

            DrawText(std::to_string(distance).c_str(), 100, 100, 24, BLACK);
            anchor_point = Position - (knob - Position);
        


        }
        else{
            drag = false;
            knob_released = true;
            player_state = JUST_SHOT;
        }
    }
    else{
        if(knob_released){
            knob.x = mknobx.update();
            knob.y = mknoby.update();
        }
        else{
            knob = Position;
        }
    }
}
void particle_physics() {
    for(int i = (int)particles.size() - 1; i >= 0; i--){
        switch(particles[i].type){
            case 1:{//text particle
                particles[i].timer += ft;
                if(particles[i].timer > particles[i].lifespan){
                    particles.erase(particles.begin() + i);
             }
                else{
                    particles[i].pos.y -= 30.0f * ft;
                    float x = 1.0f - (particles[i].timer / particles[i].lifespan) * 255;
                    Color c = {255, 255, 255, x};
                    DrawText(particles[i].text.c_str(), particles[i].pos.x + 20, particles[i].pos.y + 20, 24, c);
                    
                }
            }
        }
    }
}

int main(int argc, char* argv[]){
    ////////////////////////////VARIABLES////////////////////////////////////
    
    gameState = main_menu;
    player_state = idle;
    int width = 960; int height = 540; std::string window_name = "AntKnight";
    SetExitKey(KEY_F2);
    InitWindow(width, height, window_name.c_str());

    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

    bg_sp_sheet = LoadTexture("Assets/Texture/gui/bg_texture.png");
    lvlbg_texture = LoadTexture("Assets/Texture/gui/lvlbg_texture.png");
    play_button = LoadTexture("Assets/Texture/gui/play_button.png");
    play_button_h = LoadTexture("Assets/Texture/gui/play_button_h.png");
    quit_button = LoadTexture("Assets/Texture/gui/quit_button.png");
    quit_button_h = LoadTexture("Assets/Texture/gui/quit_button_h.png");
    menu_button = LoadTexture("Assets/Texture/gui/menu_button.png");
    menu_button_h = LoadTexture("Assets/Texture/gui/menu_button_h.png");
    logo = LoadTexture("Assets/Texture/gui/logo.png");
    bg_lvl = LoadTexture("Assets/Texture/textures/lvl_bg.png");
    bow = LoadTexture("Assets/Texture/bows/bow1/bow.png");
    arrow = LoadTexture("Assets/Texture/bows/bow1/arrow.png");
    heart = LoadTexture("Assets/Texture/gui/heart.png");
    enemy = LoadTexture("Assets/Texture/entities/enemies/enemy1.png");
    enemy_projectile_1 = LoadTexture("Assets/Texture/entities/enemies/projectile.png");
    player_idle = LoadTexture("Assets/Texture/entities/player/player_idle.png");
    player_aiming = LoadTexture("Assets/Texture/entities/player/player_aiming.png");
    plate_button = LoadTexture("Assets/Texture/gui/plate_button.png");
    plate_button_h = LoadTexture("Assets/Texture/gui/plate_button_h.png");
    death_screen = LoadTexture("Assets/Texture/gui/death_screen.png");
    next_button = LoadTexture("Assets/Texture/gui/next_button.png");
    next_button_h = LoadTexture("Assets/Texture/gui/next_button_h.png");
    restart_button = LoadTexture("Assets/Texture/gui/restart_button.png");
    restart_button_h = LoadTexture("Assets/Texture/gui/restart_button_h.png");
    win_screen = LoadTexture("Assets/Texture/gui/win_screen.png");
    shop_button = LoadTexture("Assets/Texture/gui/shop_button.png");
    shop_button_h = LoadTexture("Assets/Texture/gui/shop_button_h.png");
    shop_bg = LoadTexture("Assets/Texture/gui/shop_bg.png");
    bow = LoadTexture("Assets/Texture/bows/bow1/bow.png");
    bow1 = LoadTexture("Assets/Texture/bows/bow2/bow.png");
    bowA = LoadTexture("Assets/Texture/bows/bow1/bowA.png");
    bowB = LoadTexture("Assets/Texture/bows/bow1/bowB.png");
    bowC = LoadTexture("Assets/Texture/bows/bow1/bowC.png");
    bowD = LoadTexture("Assets/Texture/bows/bow1/bowD.png");
    super_joyful = LoadFont("Assets/fonts/SuperJoyful-lxwPq.ttf");
    //    NPatchInfo plat4e = {{0.0f, 0.0, (float)plate_button.width, (float)plate_button.height}, 4, 4, 4, 4, NPATCH_NINE_PATCH};
    //SetTextureWrap(plate_button, TEXTURE_WRAP_REPEAT);
    Rectangle play_button_rect = {500, 250, 64, 64};
    Rectangle quit_button_rect = {350, 250, 64, 64};
    Rectangle menu_button_rect = {425, 250, 64, 64};
    Rectangle logor = {100, 60, 760, 150};

    player.player = {75, 100, 48, 48};
    int RandomEl = GetRandomValue(14, 16);
    move play_button_move = {1060, 500, 1.5, RandomEl};
    move quit_button_move = {-100, 350, 1.5, RandomEl};
    move menu_button_move = {600, 250, 1.5, RandomEl};
    move mm_logo = {-100, 50, 1};

    anima x2f_1_1 = {2, 0.5};
    anima x2f_1_2 = {2, 0.5};
    anima x2f_1_3 = {2, 0.5};
    anima x2f_1_4 = {2, 0.5};
    anima x2f_1_5 = {2, 0.5};
    
    bows[1].bowt = LoadTexture("Assets/Texture/bows/bow2/bow.png");
    bows[0].bowt = LoadTexture("Assets/Texture/bows/bow1/bow.png");
    //////////////////////////////MAIN LOOP//////////////////////////////////
    while(!WindowShouldClose() and !quit){
        ////////////////////////// Repeating variables
        Vector2 mouse_pos = GetMousePosition();
        ft = GetFrameTime();
        bool left_click = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        Vector2 player_center = {player.player.x + player.player.width / 2, player.player.y + player.player.height / 2};
        mp = GetMousePosition();
        //////////////////////////
        BeginDrawing();
        //////////////////////////
        
        switch(gameState){
            
            case main_menu: {
                
                ClearBackground(BLACK);
                Texture2D current_quit = hovered(mouse_pos, quit_button_rect) ? quit_button_h : quit_button;
                Texture2D current_play = hovered(mouse_pos, play_button_rect) ? play_button_h : play_button;
                Texture2D current_menu = hovered(mouse_pos, menu_button_rect) ? menu_button_h : menu_button;
                
                quit_button_rect.x = quit_button_move.update();
                play_button_rect.x = play_button_move.update();
                menu_button_rect.y = menu_button_move.update();
                logor.y = mm_logo.update();
                
                DrawTexturePro(bg_sp_sheet, x2f_1_1.anim(bg_sp_sheet), {0, 0, width, height}, {0, 0}, 0, WHITE);
                if(DrawHTexturePro(shop_button, shop_button_h, {}, {860, 440, 64, 64}, &x2f_1_5)) gameState = shop;
                DrawTexturePro(current_play, x2f_1_2.anim(current_play), play_button_rect, {0, 0}, 0, WHITE);
                if(hovered(mouse_pos, play_button_rect) and left_click) gameState = restart;
                DrawTexturePro(current_menu, x2f_1_3.anim(current_menu), menu_button_rect, {0, 0}, 0, WHITE);
                DrawTexturePro(hovered(mouse_pos, quit_button_rect) ? quit_button_h : quit_button, x2f_1_4.anim(current_quit), quit_button_rect, {0, 0}, 0, WHITE);
                if(hovered(mouse_pos, quit_button_rect) and left_click) quit = true;
                DrawTexturePro(logo, {0, 0, 256, 64}, logor, {0, 0}, 0, WHITE);
                break;
            }
            case game: {
                
               
                p_center = {player.player.x + player.player.width / 2.0f, player.player.y + player.player.width / 2.0f};
                enemies_to_win = difficulty / 2;
                DrawTexturePro(bg_lvl, {0, 0, 160, 90}, {0, 0, 960, 540}, {0, 0}, 0, WHITE);
                arrow_physics();
                DrawTexturePro(heart, {1, 0, 15, 16}, {20, 17, 42, 42}, {0, 0}, 0, WHITE);
                DrawRectangleRounded({67, 23, 206, 27}, 0.1, 2, BLACK);
                DrawRectangle(70, 26, 200, 20, VDR);
                DrawRectangle(70, 26, player.hp * 2, 10, NRR);
                DrawRectangle(70, 36, player.hp * 2, 10, SDR);
                move_player(player);
                spawn_enemies(difficulty, 33, 45);
                particle_physics();
                enemy_processes();
                
                if(IsKeyPressed(KEY_F3)) debug = !debug;
                if (player.hp <= 0) gameState = die;
                if (enemies_killed > enemies_to_win) gameState = win;
                if(CheckCollisionPointRec(mouse_pos, {0, 30, 1000, 1000}) and IsMouseButtonPressed(MOUSE_BUTTON_LEFT) and !drag1) joystick = mouse_pos;
                draw_joystickk(joystick);   
                if (debug) DrawText(std::to_string(player_state).c_str(), 130, 130, 24, RED);
                if (debug) DrawText(std::to_string(arrows.size()).c_str(), 130, 170, 24, RED);
                if (debug) DrawText(std::to_string(enemies.size()).c_str(), 130, 190, 24, RED);
                if (debug) DrawText(std::to_string(angle).c_str(), 130, 150, 24, RED);
                float x = (200/(enemies_to_win + 1)) * enemies_killed;
                DrawRectangle((width - 200) / 2, 10, x, 15, GREEN);
                DrawRectangleLines((width - 200) / 2, 10, 200, 15, WHITE);
                break;
            }
            case win: {
                //DrawTextureNPatch(plate_button, plate, c_rec(480, 370), {0, 0}, 0, WHITE);
                //Rectangle d_r = c_rec(400, 300);
                //float size = 4.0f;
                //Rectangle s_r = {3.0f, 0.0f, d_r.width/2, d_r.height/2};
                //DrawTexturePro(plate_button, s_r, d_r, {0,0},0 , WHITE);



                static anima x22f_1_1 = {2, 0.5};
                static anima x22f_1_2 = {2, 0.5};
                static anima x22f_1_3 = {2, 0.5};
                static anima death_screen_a = {18, 0.1};
                DrawTexturePro(bg_lvl, {0, 0, 160, 90}, {0, 0, 960, 540}, {0, 0}, 0, WHITE);
                DrawRectangle(0, 0, width, height, transparent_black);
                Rectangle d = c_rec(468, 468);
                Rectangle s = {0, 0, 16, 16};
                Texture2D current_next;
                Texture2D current_menu;
                Texture2D current_restart;
                int y = 320;
                int m = 96;
                Rectangle d1 = {d.x + 330, d.y + y, m, m};
                Rectangle d2 = {d.x + 185, d.y + y, m, m};
                Rectangle d3 = {d.x + 40, d.y + y, m, m};
                if(CheckCollisionPointRec(mp, d1)){
                    current_next = next_button_h;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
                        gameState = restart;
                        difficulty += 0.5;
                    }
                }
                else{
                    current_next = next_button;
                }
                if(CheckCollisionPointRec(mp, d2)){
                    current_restart = restart_button_h;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))gameState = restart;
                }
                else{
                    current_restart = restart_button;
                }
                if(CheckCollisionPointRec(mp, d3)){
                    current_menu = menu_button_h;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) gameState = main_menu;
                }
                else{
                    current_menu  = menu_button;
                }
                
                

                DrawTexturePro(win_screen, death_screen_a.anim(win_screen), d, {0, 0}, 0, WHITE);
                DrawTexturePro(current_next, x22f_1_3.anim(current_next), d1, {0, 0}, 0, WHITE);
                DrawTexturePro(current_restart, x22f_1_2.anim(current_restart), d2, {0, 0}, 0, WHITE);// this is just a place holder for now dw i will add a restart button instead of this one right here.
                DrawTexturePro(current_menu, x22f_1_1.anim(current_menu), d3, {0, 0}, 0, WHITE);
                break;
            }
            case restart: {
                arrows.clear();
                enemies.clear();
                particles.clear();
                
                player.hp = 100;
                gameState = game;
                enemies_killed = 0;
                break;
            }
            case die: {

                static anima x22f_1_1 = {2, 0.5};
                static anima x22f_1_2 = {2, 0.5};
                static anima x22f_1_3 = {2, 0.5};
                static anima death_screen_a = {2, 0.4};
                DrawTexturePro(bg_lvl, {0, 0, 160, 90}, {0, 0, 960, 540}, {0, 0}, 0, WHITE);
                DrawRectangle(0, 0, width, height, transparent_black);
                Rectangle d = c_rec(468, 468);
                Rectangle s = {0, 0, 16, 16};
                Texture2D current_next;
                Texture2D current_menu;
                Texture2D current_restart;
                int y = 320;
                int m = 96;
                //Rectangle d1 = {d.x + 330, d.y + y, m, m};
                Rectangle d2 = {d.x + 330, d.y + y, m, m};
                Rectangle d3 = {d.x + 40, d.y + y, m, m};
                
                if(CheckCollisionPointRec(mp, d2)){
                    current_restart = restart_button_h;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))gameState = restart;
                }
                else{
                    current_restart = restart_button;
                }
                if(CheckCollisionPointRec(mp, d3)){
                    current_menu = menu_button_h;
                    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) gameState = main_menu; 
                }
                else{
                    current_menu  = menu_button;
                }
                
                

                DrawTexturePro(death_screen, death_screen_a.anim(death_screen), d, {0, 0}, 0, WHITE);
                DrawTexturePro(current_restart, x22f_1_2.anim(current_restart), d2, {0, 0}, 0, WHITE);// this is just a place holder for now dw i will add a restart button instead of this one right here.
                DrawTexturePro(current_menu, x22f_1_1.anim(current_menu), d3, {0, 0}, 0, WHITE);
                break;
            }
            case shop: {
                DrawTexturePro(shop_bg, {0, 0, 240, 135}, {0, 0, 960, 540}, {0, 0}, 0, WHITE);
                DrawRectangle(515, 245, 410, 210, BLACK);
                DrawRectangle(520, 250, 400, 200, EXTRA_DARK_BLUE);
                anima animaa = {1, 1};
                DrawLineEx({480, 0}, {480, 540}, 4, top_h);
                static int selected_item = -1;
                for(int i = (int)bows.size() - 1; i >= 0; i--){
                    if (DrawHTexturePro(plate_button, plate_button_h, {0, 0, 16, 16}, {bows[i].shop}, &animaa))selected_item = bows[i].id;
                    DrawTexturePro(bows[i].bowt, {0, 0, 32, 32}, {bows[i].shop.x + 16, bows[i].shop.y + 16, 64, 64}, {0, 0}, 0, WHITE);
                    
                }
                if(selected_item != -1) DrawTextPro(super_joyful, bows[selected_item].properties, {525, 270}, {0, 0}, 0, 24, 2.0f, WHITE);
                break;
            }
        };
        
        //DrawRectangleLines(player.player.x, player.player.y, player.player.width, player.player.height, LIME);
        //DrawRectangleV(player_center, {3, 3}, MAGENTA);
        //if(IsCursorOnScreen())DrawCircle(mouse_pos.x, mouse_pos.y, 30, TRANSPARENT_WHITE);
        //////////////////////////
        
        std::string mx = std::to_string((int)GetMousePosition().x);
        std::string my = std::to_string((int)GetMousePosition().y);
        DrawText(mx.c_str(), 50, 50, 28, BLACK);
        DrawText(my.c_str(), 120, 50, 28, BLACK);
        EndDrawing();
        
    }
    //////////////////////////////End Of Loop////////////////////////////////
    UnloadTexture(quit_button);
    UnloadTexture(quit_button_h);
    UnloadTexture(play_button);
    UnloadTexture(play_button_h);
    UnloadTexture(bg_sp_sheet);
    UnloadTexture(play_button);
    UnloadTexture(play_button_h);
    UnloadTexture(menu_button);
    UnloadTexture(menu_button_h);
    UnloadTexture(heart);
    UnloadTexture(logo);        CloseWindow();
}