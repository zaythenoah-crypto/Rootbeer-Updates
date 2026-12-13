#include "PlayerHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "ModMenu.h"
#include "Utils.h"

#include <cmath>

#define LOG_TAG "KordMod_PlayerHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace PlayerHooks {

// Original function pointers
using Player_Update_t = void(*)(Player*);
using Player_Step_t = void(*)(Player*);
using Player_Teleport_t = void(*)(Player*, Vector3);
using Player_IsHandTouching_t = bool(*)(Player*, bool);
using Player_Turn_t = void(*)(Player*, float);
using Player_IterativeCollisionSphereCast_t = bool(*)(Player*, Vector3, float, Vector3, float, Vector3*, bool);
using Player_CollisionsSphereCast_t = bool(*)(Player*, Vector3, float, Vector3, float, Vector3*, void*);
using Player_StoreVelocities_t = void(*)(Player*);
using Player_InitializeValues_t = void(*)(Player*);
using Player_CurrentLeftHandPosition_t = Vector3(*)(Player*);
using Player_CurrentRightHandPosition_t = Vector3(*)(Player*);
using Player_PositionWithOffset_t = Vector3(*)(Player*, Transform*, Vector3);

static Player_Update_t g_Original_Update = nullptr;
static Player_Step_t g_Original_Step = nullptr;
static Player_Teleport_t g_Original_Teleport = nullptr;
static Player_IsHandTouching_t g_Original_IsHandTouching = nullptr;
static Player_Turn_t g_Original_Turn = nullptr;
static Player_IterativeCollisionSphereCast_t g_Original_IterativeCollisionSphereCast = nullptr;
static Player_CollisionsSphereCast_t g_Original_CollisionsSphereCast = nullptr;
static Player_StoreVelocities_t g_Original_StoreVelocities = nullptr;
static Player_InitializeValues_t g_Original_InitializeValues = nullptr;
static Player_CurrentLeftHandPosition_t g_Original_CurrentLeftHandPosition = nullptr;
static Player_CurrentRightHandPosition_t g_Original_CurrentRightHandPosition = nullptr;
static Player_PositionWithOffset_t g_Original_PositionWithOffset = nullptr;

// State tracking
static Vector3 g_LastPosition = {0, 0, 0};
static Vector3 g_FlyVelocity = {0, 0, 0};
static bool g_WasFlying = false;
static float g_NoclipTimer = 0.0f;

// Hook: Player::Update
void HK_Player_Update(Player* self) {
    // Call original first
    if (g_Original_Update) g_Original_Update(self);

    if (!self || !g_Settings.speedHack && !g_Settings.flyMode && !g_Settings.noclipMode && !g_Settings.godMode) {
        return;
    }

    // Get rigidbody
    Rigidbody* rb = self->playerRigidBody;
    if (!rb) return;

    float deltaTime = Time::get_deltaTime();

    // === FLY MODE ===
    if (g_Settings.flyMode) {
        Vector3 move = {0, 0, 0};

        // Get input from VR controllers
        // Left thumbstick for movement
        Vector2 leftStick = VRInput::GetAxis2D(0); // PrimaryThumbstick (left)
        // Right thumbstick for up/down
        Vector2 rightStick = VRInput::GetAxis2D(1); // SecondaryThumbstick (right)
        // Triggers for speed boost
        float leftTrigger = VRInput::GetAxis1D(0); // PrimaryIndexTrigger (left)
        float rightTrigger = VRInput::GetAxis1D(1); // SecondaryIndexTrigger (right)

        float speed = g_Settings.flySpeed * (1.0f + leftTrigger + rightTrigger) * deltaTime;

        // Forward/backward (left stick Y)
        if (fabsf(leftStick.y) > 0.1f) {
            // Get camera forward (head transform)
            Transform* headTransform = Player::Instance->headCollider ?
                reinterpret_cast<Transform*>(Player::Instance->headCollider) : nullptr;
            if (headTransform) {
                Vector3 forward = {headTransform->rotation.x, headTransform->rotation.y, headTransform->rotation.z};
                // Simplified: use Y rotation for forward
                float yaw = headTransform->rotation.y;
                move.x += sinf(yaw) * leftStick.y * speed;
                move.z += cosf(yaw) * leftStick.y * speed;
            }
        }

        // Strafe (left stick X)
        if (fabsf(leftStick.x) > 0.1f) {
            Transform* headTransform = Player::Instance->headCollider ?
                reinterpret_cast<Transform*>(Player::Instance->headCollider) : nullptr;
            if (headTransform) {
                float yaw = headTransform->rotation.y;
                move.x += cosf(yaw) * leftStick.x * speed;
                move.z -= sinf(yaw) * leftStick.x * speed;
            }
        }

        // Up/down (right stick Y or grip buttons)
        bool gripLeft = VRInput::GetButton(KordOffsets::VRInput::Button_LHandTrigger);
        bool gripRight = VRInput::GetButton(KordOffsets::VRInput::Button_RHandTrigger);

        if (rightStick.y > 0.1f || gripLeft) move.y += speed;
        if (rightStick.y < -0.1f || gripRight) move.y -= speed;

        // Apply velocity directly
        rb->velocity = move;
        rb->useGravity = false;
        rb->isKinematic = false;

        g_WasFlying = true;
    } else if (g_WasFlying) {
        rb->useGravity = true;
        g_WasFlying = false;
    }

    // === NOCLIP MODE ===
    if (g_Settings.noclipMode) {
        // Disable colliders
        if (self->headCollider) {
            Collider* hc = reinterpret_cast<Collider*>(self->headCollider);
            hc->enabled = false;
        }
        if (self->bodyCollider) {
            Collider* bc = reinterpret_cast<Collider*>(self->bodyCollider);
            bc->enabled = false;
        }

        // Allow movement through walls by modifying collision checks
        self->disableMovement = false;

        g_NoclipTimer += deltaTime;
    } else {
        // Re-enable colliders
        if (self->headCollider) {
            Collider* hc = reinterpret_cast<Collider*>(self->headCollider);
            hc->enabled = true;
        }
        if (self->bodyCollider) {
            Collider* bc = reinterpret_cast<Collider*>(self->bodyCollider);
            bc->enabled = true;
        }
        g_NoclipTimer = 0.0f;
    }

    // === SPEED HACK ===
    if (g_Settings.speedHack && !g_Settings.flyMode) {
        // Multiply velocity
        rb->velocity.x *= g_Settings.speedMultiplier;
        rb->velocity.z *= g_Settings.speedMultiplier;

        // Also increase velocity limit
        self->velocityLimit = 100.0f * g_Settings.speedMultiplier;
        self->maxJumpSpeed = 20.0f * g_Settings.jumpMultiplier;
        self->jumpMultiplier = g_Settings.jumpMultiplier;
    }

    // === INFINITE JUMP / SUPER JUMP ===
    if (g_Settings.infiniteJump || g_Settings.superJump) {
        // Check if either hand is touching (can jump)
        bool leftTouching = self->wasLeftHandTouching;
        bool rightTouching = self->wasRightHandTouching;

        // Also check triggers for jump
        bool leftTrigger = VRInput::GetButtonDown(KordOffsets::VRInput::Button_LIndexTrigger);
        bool rightTrigger = VRInput::GetButtonDown(KordOffsets::VRInput::Button_RIndexTrigger);

        if ((leftTouching || rightTouching) && (leftTrigger || rightTrigger || Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton0))) {
            Vector3 jumpForce = {0, g_Settings.jumpHeight, 0};
            rb->velocity.y = g_Settings.jumpHeight;
        }
    }

    // === NO FALL DAMAGE ===
    if (g_Settings.noFallDamage) {
        // Prevent negative velocity from going too high (fall damage threshold)
        if (rb->velocity.y < -30.0f) {
            rb->velocity.y = -30.0f;
        }
    }

    // === GOD MODE ===
    if (g_Settings.godMode || g_Settings.infiniteHealth) {
        // This would need health component hooking
        // For now, prevent death zones
        self->disableMovement = false;
    }

    // === AUTO CLIMB ===
    if (g_Settings.autoClimb) {
        // Increase unStickDistance and reduce precision for easier climbing
        self->unStickDistance = 0.5f;
        self->defaultPrecision = 0.01f;
        self->defaultSlideFactor = 0.0f;
    }

    // Update last position for teleport
    if (self->transform) {
        g_LastPosition = self->transform->position;
    }
}

// Hook: Player::Step (called per physics step)
void HK_Player_Step(Player* self) {
    if (g_Original_Step) g_Original_Step(self);

    // Additional physics modifications
    if (g_Settings.flyMode || g_Settings.noclipMode) {
        Rigidbody* rb = self->playerRigidBody;
        if (rb) {
            // Zero out gravity effect
            rb->useGravity = false;
        }
    }
}

// Hook: Player::Teleport
void HK_Player_Teleport(Player* self, Vector3 position) {
    // Allow teleport always in mod menu
    if (g_Settings.flyMode) {
        if (g_Original_Teleport) g_Original_Teleport(self, position);
        return;
    }

    if (g_Original_Teleport) g_Original_Teleport(self, position);
}

// Hook: Player::IsHandTouching - always return true for climbing
bool HK_Player_IsHandTouching(Player* self, bool forLeftHand) {
    if (g_Settings.autoClimb) {
        return true; // Always can climb
    }
    if (g_Original_IsHandTouching) return g_Original_IsHandTouching(self, forLeftHand);
    return false;
}

// Hook: Player::Turn - modify turn speed
void HK_Player_Turn(Player* self, float degrees) {
    if (g_Settings.speedHack) {
        degrees *= g_Settings.speedMultiplier;
    }
    if (g_Original_Turn) g_Original_Turn(self, degrees);
}

// Hook: Player::IterativeCollisionSphereCast - bypass for noclip
bool HK_Player_IterativeCollisionSphereCast(Player* self, Vector3 startPosition, float sphereRadius,
    Vector3 movementVector, float precision, Vector3* endPosition, bool singleHand) {

    if (g_Settings.noclipMode) {
        if (endPosition) *endPosition = startPosition + movementVector;
        return false; // No collision
    }

    if (g_Original_IterativeCollisionSphereCast) {
        return g_Original_IterativeCollisionSphereCast(self, startPosition, sphereRadius,
            movementVector, precision, endPosition, singleHand);
    }
    return false;
}

// Hook: Player::CollisionsSphereCast - bypass for noclip
bool HK_Player_CollisionsSphereCast(Player* self, Vector3 startPosition, float sphereRadius,
    Vector3 movementVector, float precision, Vector3* finalPosition, void* hitInfo) {

    if (g_Settings.noclipMode) {
        if (finalPosition) *finalPosition = startPosition + movementVector;
        return false; // No collision
    }

    if (g_Original_CollisionsSphereCast) {
        return g_Original_CollisionsSphereCast(self, startPosition, sphereRadius,
            movementVector, precision, finalPosition, hitInfo);
    }
    return false;
}

// Hook: Player::StoreVelocities - modify for speed hack
void HK_Player_StoreVelocities(Player* self) {
    if (g_Original_StoreVelocities) g_Original_StoreVelocities(self);

    if (g_Settings.speedHack && self->velocityHistorySize > 0) {
        // Scale stored velocities
        for (int i = 0; i < self->velocityHistorySize; i++) {
            self->velocityHistory[i].x *= g_Settings.speedMultiplier;
            self->velocityHistory[i].z *= g_Settings.speedMultiplier;
        }
        self->currentVelocity.x *= g_Settings.speedMultiplier;
        self->currentVelocity.z *= g_Settings.speedMultiplier;
    }
}

// Hook: Player::InitializeValues - apply our settings on init
void HK_Player_InitializeValues(Player* self) {
    if (g_Original_InitializeValues) g_Original_InitializeValues(self);

    // Apply mod settings to player values
    if (g_Settings.speedHack) {
        self->velocityLimit = 100.0f * g_Settings.speedMultiplier;
        self->maxJumpSpeed = 20.0f * g_Settings.jumpMultiplier;
        self->jumpMultiplier = g_Settings.jumpMultiplier;
    }

    if (g_Settings.autoClimb) {
        self->unStickDistance = 0.5f;
        self->defaultPrecision = 0.01f;
        self->defaultSlideFactor = 0.0f;
        self->maxArmLength = 10.0f;
    }

    if (g_Settings.superJump) {
        self->maxJumpSpeed = g_Settings.jumpHeight;
        self->jumpMultiplier = 5.0f;
    }
}

// Hook: Player::CurrentLeftHandPosition
Vector3 HK_Player_CurrentLeftHandPosition(Player* self) {
    Vector3 pos = {0, 0, 0};
    if (g_Original_CurrentLeftHandPosition) pos = g_Original_CurrentLeftHandPosition(self);

    // Modify for reach hacks
    if (g_Settings.autoClimb) {
        pos.z += 2.0f; // Extend reach
    }
    return pos;
}

// Hook: Player::CurrentRightHandPosition
Vector3 HK_Player_CurrentRightHandPosition(Player* self) {
    Vector3 pos = {0, 0, 0};
    if (g_Original_CurrentRightHandPosition) pos = g_Original_CurrentRightHandPosition(self);

    if (g_Settings.autoClimb) {
        pos.z += 2.0f;
    }
    return pos;
}

// Hook: Player::PositionWithOffset
Vector3 HK_Player_PositionWithOffset(Player* self, Transform* transformToModify, Vector3 offsetVector) {
    Vector3 pos = {0, 0, 0};
    if (g_Original_PositionWithOffset) pos = g_Original_PositionWithOffset(self, transformToModify, offsetVector);

    // Extend reach
    if (g_Settings.autoClimb) {
        pos = pos + (offsetVector * 3.0f);
    }
    return pos;
}

// Install all player hooks
void InstallHooks() {
    LOGI("Installing Player hooks...");

    HOOK_METHOD(Player, Update, HK_Player_Update, g_Original_Update);
    HOOK_METHOD(Player, Step, HK_Player_Step, g_Original_Step);
    HOOK_METHOD(Player, Teleport, HK_Player_Teleport, g_Original_Teleport);
    HOOK_METHOD(Player, IsHandTouching, HK_Player_IsHandTouching, g_Original_IsHandTouching);
    HOOK_METHOD(Player, Turn, HK_Player_Turn, g_Original_Turn);
    HOOK_METHOD(Player, IterativeCollisionSphereCast, HK_Player_IterativeCollisionSphereCast, g_Original_IterativeCollisionSphereCast);
    HOOK_METHOD(Player, CollisionsSphereCast, HK_Player_CollisionsSphereCast, g_Original_CollisionsSphereCast);
    HOOK_METHOD(Player, StoreVelocities, HK_Player_StoreVelocities, g_Original_StoreVelocities);
    HOOK_METHOD(Player, InitializeValues, HK_Player_InitializeValues, g_Original_InitializeValues);
    HOOK_METHOD(Player, CurrentLeftHandPosition, HK_Player_CurrentLeftHandPosition, g_Original_CurrentLeftHandPosition);
    HOOK_METHOD(Player, CurrentRightHandPosition, HK_Player_CurrentRightHandPosition, g_Original_CurrentRightHandPosition);
    HOOK_METHOD(Player, PositionWithOffset, HK_Player_PositionWithOffset, g_Original_PositionWithOffset);

    LOGI("Player hooks installed successfully");
}

} // namespace PlayerHooks