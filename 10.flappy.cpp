
#include<raylib.h>
#include<cmath>
#include<vector>
using namespace std;

#define Width 800
#define Height 900
#define g 9.8
#define gap 250
#define speed 6

class ball;
class obstacle;
class rect;

class rect{
    public:
    int x;
    int y;
    int width;
    int height;
    void set_rect(int x,int y,int width,int height){
        this->x=x;
        this->y=y;
        this->width=width;
        this->height=height;
    }
};
class obstable{
    public:
    int y;
    int x;
    rect top;
    rect top_lid;
    rect bottom;
    rect bottom_lid;
    void set(int x,int y){
        this->y=y;
        this->x=x;
        //x=Width-25;
        top.set_rect(x,0,50,y-gap*0.5);
        top_lid.set_rect(x-13,y-gap*0.5,75,20);
        bottom.set_rect(x,y+gap*0.5,50,(Height-y-gap*0.5));
        bottom_lid.set_rect(x-13,y+gap*0.5,75,20);
    }
    void move() {
        x -= speed;
        top.x = x;
        top_lid.x=x-13;
        bottom.x = x;
        bottom_lid.x=x-13;
    }
    void draw(){
        DrawRectangle(top.x,top.y,top.width,top.height,GREEN);
        DrawRectangle(top_lid.x,top_lid.y,top_lid.width,top_lid.height,GREEN);
        DrawRectangle(bottom.x,bottom.y,bottom.width,bottom.height,GREEN);
        DrawRectangle(bottom_lid.x,bottom_lid.y,bottom_lid.width,bottom_lid.height,GREEN);
    }

};


class ball{
    public:
    float x;
    float y;
    int radius;
    float velocity_y=-25;
    void set(int x,int y,int radius){
        this->x=x;
        this->y=y;
        this->radius=radius;
    }
    void move(){
        velocity_y=velocity_y + g*0.75*0.416;
        y=y+velocity_y;
        if(IsKeyPressed(KEY_SPACE)){
        velocity_y = -25;
        }
    }
    bool collision(obstable &o) {
        Vector2 center = {x, y};
        if (CheckCollisionCircleRec(center, radius,
            {(float)o.top.x, (float)o.top.y,
            (float)o.top.width, (float)o.top.height}))
            return true;
        if (CheckCollisionCircleRec(center, radius,
            {(float)o.bottom.x, (float)o.bottom.y,
            (float)o.bottom.width, (float)o.bottom.height}))
            return true;
        if (CheckCollisionCircleRec(center, radius,
            {(float)o.top_lid.x, (float)o.top_lid.y,
            (float)o.top_lid.width, (float)o.top_lid.height}))
            return true;
        if (CheckCollisionCircleRec(center, radius,
            {(float)o.bottom_lid.x, (float)o.bottom_lid.y,
            (float)o.bottom_lid.width, (float)o.bottom_lid.height}))
            return true;
        return false;
    }
    bool collision_boundary(){
        if(y+radius>Height){
            y=Height-radius;
            velocity_y=0;
             return true;
        }
        if(y-radius<0){
            y=radius;
            velocity_y=0;
             return true;
        }      
        return false;
    }
    void draw(Texture2D img){
        DrawTexturePro(
        img,
        {0, 0, (float)img.width, (float)img.height},
        {x - radius, y - radius,
        (float)radius * 2, (float)radius * 2},
        {0, 0},
        0,
        WHITE
    );
    }
};

int main(){
    InitWindow(Width,Height,"flappy boi");
    SetTargetFPS(24);
    //initialize
    ball b;
    vector<obstable> v(4);
    int score=0;
    int state=0;
    const char* title="";
    const char* subtitle="";
    int titleWidth=0;
    int subtitleWidth=0;

    Texture2D up = LoadTexture("UP.png");
    Texture2D down = LoadTexture("DOWN.png");
    Texture2D back = LoadTexture("back.png");
    
    for(int i = 0; i < v.size(); i++) {
        v[i].set(Width-25, GetRandomValue(250, 650));
        v[i].x = Width + i * 350;
        v[i].top.x = v[i].x;
        v[i].bottom.x = v[i].x;
    }
    
    b.set(150,Height/2,40);
    while (!WindowShouldClose()){
        Vector2 mouse = GetMousePosition();
        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexturePro(
            back,
            {0, 0, (float)back.width, (float)back.height},
            {0, 0, Width, Height},
            {0, 0},
            0,
            WHITE
        );
        switch (state)
        {
        case 0:
            title = "PLAY";
            subtitle = "Press SPACE to start";
            titleWidth = MeasureText(title, 50);
            subtitleWidth = MeasureText(subtitle, 20);
            DrawText(title, (Width - titleWidth)/2, Height/2 - 50, 50, WHITE);
            DrawText(subtitle, (Width - subtitleWidth)/2, Height/2 + 20, 20, LIGHTGRAY);
            if(IsKeyPressed(KEY_SPACE)){
                state=1;         
            }
            break;
        case 1:
            for(auto &o : v) {
                o.move();
                if(abs(o.x-b.x)<3){score++;}
                o.draw();
                if(b.collision(o)){
                    state=2;
                }
            }
            if(v[0].x<-50){ 
                for(int i=0;i<3;i++){
                    v[i]=v[i+1];
                }
                v[3].set(v[2].x+350, GetRandomValue(250, 650));
            }
            b.move();
            if(b.collision_boundary()){ 
                state=2;
            }
            if(b.velocity_y<=0){ 
                b.draw(up);
            }
            else{
                b.draw(down);
            }
            DrawText(TextFormat("Score: %d", score), 20, 20, 30, WHITE);
            break;
        case 2:
            title = "END ";
            subtitle = "Press r to restart";
            titleWidth = MeasureText(title, 50);
            subtitleWidth = MeasureText(subtitle, 20);
            DrawText(title, (Width - titleWidth)/2, Height/2 - 50, 50, WHITE);
            DrawText(subtitle, (Width - subtitleWidth)/2, Height/2 + 20, 20, LIGHTGRAY);
            DrawText(TextFormat("Score: %d", score), 20, 20, 30, WHITE);
            if(IsKeyPressed(KEY_R)){
                state=0;
                b.set(150,Height/2,50);
                for(int i = 0; i < v.size(); i++) {
                    v[i].set(Width-25, GetRandomValue(250, 650));
                    v[i].x = Width + i * 350;
                    v[i].top.x = v[i].x;
                    v[i].bottom.x = v[i].x;
                }      
                score=0; 
            }
            break;
        default:
            break;
        }
        
        
        EndDrawing();
     }
    UnloadTexture(up);
    UnloadTexture(down);
    UnloadTexture(back);
     CloseWindow();
     return 0;
}