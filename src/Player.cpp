#include "GameAudio.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <cmath>
#include "Item.h"
#include "Timer.h"

Player::Player() :
    pos{ 0, 0 }
    , spd{ 0.0f }
    , canJump{ true }
    , facing{ 'l' }
    , canDash{ true }
    , g{ 400 }
    , moveSpeed{ 200.0f }
    , jumpSpeed{ 250.0f }
    , speedMult{ 1.0f }
    , clouds{ 0 }
    , shoes{ 0 }
    , canCloud{ true }
    , cooldownOn{ false }
    , shoesInUse{ false }
    , shoeTimer{ Timer(3.0f) }
    , shoeCooldown{ Timer(5.0f) }
{
}

Player::~Player() {}


void Player::UseCloud()
{
    spd = -jumpSpeed;
    canCloud = false;
    GameAudio::Get().Play(GameAudio::PowerUp);

}

void Player::UseShoes()
{
    speedMult = 2.0f;
    GameAudio::Get().Play(GameAudio::Shoes);

    // Activate cooldown functionality
    shoeTimer.start();
    shoesInUse = true;
}

void Player::AddItem(Item newItem)
{
    if (newItem.type == ItemTypes::BOTTLECLOUD) {
        clouds++;
    }
    else if (newItem.type == ItemTypes::COOLSHOES) {
        shoes++;
    }
}

void Player::UpdatePlayer(Obstacle* envItems, float deltaTime) {
    const Vector2 previous = pos;
    const bool wasGrounded = canJump && std::fabs(spd) < 0.001f;
    if (IsKeyDown(KEY_LEFT)) {
        pos.x -= (moveSpeed * speedMult) * deltaTime;
        facing = 'l';
    }
    if (IsKeyDown(KEY_RIGHT)) {
        pos.x += (moveSpeed * speedMult) * deltaTime;
        facing = 'r';
    }
    if (IsKeyDown(KEY_DOWN)) spd += g * deltaTime * 2;

    if (IsKeyDown(KEY_LEFT_SHIFT) && canDash) {
        if (facing == 'r') {
            moveSpeed += 150;

        }
        else if (facing == 'l') {
            moveSpeed += 150;
        }
        canDash = false;
        if (IsKeyPressed(KEY_LEFT_SHIFT)) GameAudio::Get().Play(GameAudio::Dash);
    }
    if (IsKeyDown(KEY_SPACE) && canJump) // FOR DOUBLE JUMP: when you collide with the item that gives you another jump, set canJump to true
    {
        spd = -jumpSpeed;
        canJump = false;
        GameAudio::Get().Play(GameAudio::Jump);
    }

    // Cloud item
    if (IsKeyPressed(KEY_Z) && clouds > 0 && canCloud) { 
        UseCloud(); 
        clouds--;
    }
    // Shoes item
    if (IsKeyDown(KEY_X) && shoes > 0 && !cooldownOn && !shoesInUse) {
        UseShoes();
        shoes--;
    }

    if (shoesInUse) {
        if (shoeTimer.isStopped()) {
            // Switch off shoes effect, start cooldown
            speedMult = 1.0f;
            shoesInUse = false;
            cooldownOn = true;
            shoeCooldown.start();
        }
        shoeTimer.updateTime();
    }
    else if (cooldownOn) {
        if (shoeCooldown.isStopped()) {
            // Switch off cooldown
            cooldownOn = false;
        }
        shoeCooldown.updateTime();
    }

    
    bool hitObstacle = false;
    if (!envItems->shapes.empty())
    {
        const Vector2 proposed = {pos.x, previous.y + spd * deltaTime};
        Vector2 contact = {};
        float bestDistance = std::numeric_limits<float>::max();
        for (const Platform* shape : envItems->shapes)
        {
            float oldSurface, newSurface;
            // Follow the same slope while grounded, but never glue a jump to it.
            if (spd >= 0 && spd <= 0.001f && shape->SurfaceAt(previous.x, oldSurface)
                && std::fabs(previous.y-oldSurface)<0.1f && shape->SurfaceAt(pos.x,newSurface))
            {
                pos.y=newSurface; bestDistance=std::numeric_limits<float>::max(); hitObstacle=true; break;
            }
            Vector2 hit;
            if (spd > 0 && shape->Landing(previous,proposed,hit))
            {
                const float distance=(hit.x-previous.x)*(hit.x-previous.x)+(hit.y-previous.y)*(hit.y-previous.y);
                if(distance<bestDistance){bestDistance=distance;contact=hit;hitObstacle=true;}
            }
        }
        if(hitObstacle)
        {
            if(bestDistance<std::numeric_limits<float>::max())pos=contact;
            spd=0; moveSpeed=200; canJump=true; canCloud=true; canDash=true;
        }
        else {pos.y=proposed.y; spd+=g*deltaTime; canJump=false;}
    }
    else
    {
    bool hitObstacle = false;

        for (const Rectangle& rect : envItems->rect)

        {
            Vector2* p = &(pos);
            envItems->blocking = true;
            for (int i = 0; i < static_cast<int>(envItems->rect.size()); i++) {

                if (envItems->blocking &&
                    envItems->rect[i].x <= p->x &&
                    envItems->rect[i].x + envItems->rect[i].width >= p->x &&
                    envItems->rect[i].y >= p->y &&
                    envItems->rect[i].y <= p->y + spd * deltaTime)
                {
                    hitObstacle = true;
                    spd = 0.0f;
                    moveSpeed = 200.0f;
                    p->y = envItems->rect[i].y;
                    break;
                }
            }
        }

        if (!hitObstacle)
        {
            pos.y += spd * deltaTime;
            spd += g * deltaTime;
            canJump = false;
        }
        else {
            canJump = true;
            canCloud = true;
            canDash = true;
        }
    }

    const bool grounded = canJump && std::fabs(spd) < 0.001f;
    if (!wasGrounded && grounded) GameAudio::Get().Play(GameAudio::Landing);
    GameAudio::Get().SetWalking(grounded && std::fabs(pos.x-previous.x)>0.01f);
    }


void Player::Move(float deltaTime) { // temporary, basic movement

    if (IsKeyDown(KEY_LEFT)) pos.x -= moveSpeed * deltaTime;
    if (IsKeyDown(KEY_RIGHT)) pos.x += moveSpeed * deltaTime;
    if (IsKeyDown(KEY_DOWN)) pos.y += moveSpeed * deltaTime;
    if (IsKeyDown(KEY_SPACE)) {
        pos.y -= jumpSpeed * deltaTime;
    }
    else {
        pos.y += g * deltaTime;
        if (pos.y > 430) {
            pos.y = 430;
        }
    }
}