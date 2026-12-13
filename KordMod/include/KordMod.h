#pragma once

#include <cstdint>
#include <jni.h>

// Global accessors
namespace KordMod {
    extern uintptr_t g_Il2CppBase;
    extern void* g_Il2CppDomain;
    extern void* g_Il2CppAssembly;
    extern void* g_Il2CppImage;
    extern JavaVM* g_JavaVM;
    extern jobject g_UnityPlayerActivity;

    inline uintptr_t RVA(uintptr_t offset) {
        return g_Il2CppBase + offset;
    }

    inline void* GetMethodPtr(uintptr_t rva) {
        return reinterpret_cast<void*>(RVA(rva));
    }
}

// Mod settings structure
struct ModSettings {
    // Movement
    bool flyMode = false;
    bool noclipMode = false;
    bool speedHack = false;
    float speedMultiplier = 3.0f;
    float jumpMultiplier = 3.0f;
    bool infiniteJump = false;
    bool autoClimb = false;
    float flySpeed = 10.0f;

    // Combat
    bool infiniteAmmo = false;
    bool rapidFire = false;
    float fireRateMultiplier = 10.0f;
    bool noRecoil = false;
    bool noSpread = false;
    float rangeMultiplier = 100.0f;
    bool oneHitKill = false;
    bool autoAim = false;
    float aimbotFOV = 90.0f;
    bool silentAim = false;
    bool shootThroughWalls = false;

    // Player
    bool godMode = false;
    bool infiniteHealth = false;
    bool noFallDamage = false;
    bool invisible = false;
    bool noClip = false;
    bool superJump = false;
    float jumpHeight = 10.0f;

    // Visuals
    bool playerESP = false;
    bool enemyESP = false;
    bool itemESP = false;
    bool showNames = true;
    bool showDistance = true;
    bool showHealth = true;
    bool showWeapon = true;
    bool chams = false;
    bool wireframe = false;
    float espDistance = 500.0f;
    uint32_t espColorFriend = 0xFF00FF00;
    uint32_t espColorEnemy = 0xFFFF0000;
    uint32_t espColorOwner = 0xFF00FFFF;
    uint32_t espColorStaff = 0xFFFFFF00;

    // Enemy AI
    bool disableLurkers = false;
    bool disableTiho = false;
    bool disableMimicTutor = false;
    bool disableJesusBaby = false;
    bool freezeEnemies = false;
    bool enemiesIgnorePlayer = false;
    float enemySpeedMultiplier = 0.0f;

    // Network/Owner
    bool showPlayerList = false;
    bool showOwnerTag = true;
    bool showStaffTag = true;
    bool forceOwner = false;
    bool forceStaff = false;
    bool antiKick = true;
    bool antiBan = true;
    bool spoofName = false;
    char spoofedName[64] = "KordMod User";

    // Game Systems (NEW from dump analysis)
    // VersionCheck
    bool bypassVersionCheck = false;
    bool spoofVersion = false;
    char spoofedVersion[32] = "999.999.999";

    // TagGame
    bool tagGameControl = false;
    bool forceTagger = false;
    float tagRadiusMultiplier = 100.0f;
    bool noMimic = true;
    bool instantRoundEnd = false;
    float roundEndDelay = 0.0f;
    bool forceMaster = false;
    bool doorAlwaysOpen = false;

    // Schizo (Horror Events)
    bool schizoControl = false;
    bool disableSchizo = false;
    bool forceSchizoCue = false;
    int forceSchizoStage = 0; // 0=none, 1=Faces, 2=Stare, 3=Charge
    float schizoEveryMultiplier = 0.0f; // 0 = disable

    // NeverAlone (Auto-matchmaking)
    bool neverAloneControl = false;
    bool disableAutoHop = false;
    float aloneTimeMultiplier = 100.0f;
    bool forceStayInRoom = false;

    // Glitches (Visual Effects)
    bool glitchesControl = false;
    bool spamGlitches = false;
    float glitchEveryMultiplier = 100.0f;
    bool forceGhostSprite = false;
    bool forceTPose = false;
    bool forceSoundGlitch = false;
    bool forceAvatarGlitch = false;

    // ColorGrade (Post-Processing)
    bool colorGradeControl = false;
    bool nightVision = false;
    bool thermalVision = false;
    bool customColorGrade = false;
    float customExposure = 1.0f;
    float customContrast = 1.0f;
    float customSaturation = 1.0f;
    Vector3 customTint = {1.0f, 1.0f, 1.0f};
    Vector3 customShadows = {0.0f, 0.0f, 0.0f};
    Vector3 customHighlights = {1.0f, 1.0f, 1.0f};

    // VoiceMouthMove
    bool voiceMouthControl = false;
    bool muteAllVoices = false;
    bool fakeMouthMovement = false;

    // HandStepSounds
    bool handStepControl = false;
    bool silentSteps = false;
    float stepVolumeMultiplier = 1.0f;
    bool customStepSounds = false;

    // Soundboard
    bool soundboardEnabled = true;
    float soundboardVolume = 1.0f;
    int currentSoundIndex = 0;

    // Menu
    bool menuOpen = false;
    bool holdToOpen = true; // Hold Y button
    int menuTab = 0;
    float menuScale = 1.0f;
    int menuX = 50;
    int menuY = 50;
};

// Global settings instance
extern ModSettings g_Settings;

// Function to save/load settings
void SaveSettings();
void LoadSettings();

// Logging macros
#define MOD_LOG(fmt, ...) __android_log_print(ANDROID_LOG_INFO, "KordMod", fmt, ##__VA_ARGS__)
#define MOD_LOG_ERROR(fmt, ...) __android_log_print(ANDROID_LOG_ERROR, "KordMod", fmt, ##__VA_ARGS__)
#define MOD_LOG_WARN(fmt, ...) __android_log_print(ANDROID_LOG_WARN, "KordMod", fmt, ##__VA_ARGS__)
#define MOD_LOG_DEBUG(fmt, ...) __android_log_print(ANDROID_LOG_DEBUG, "KordMod", fmt, ##__VA_ARGS__)

// Unity Vector3
struct Vector3 {
    float x, y, z;
    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    Vector3 operator+(const Vector3& other) const { return Vector3(x + other.x, y + other.y, z + other.z); }
    Vector3 operator-(const Vector3& other) const { return Vector3(x - other.x, y - other.y, z - other.z); }
    Vector3 operator*(float scalar) const { return Vector3(x * scalar, y * scalar, z * scalar); }
    Vector3 operator/(float scalar) const { return Vector3(x / scalar, y / scalar, z / scalar); }
    float Length() const { return sqrtf(x*x + y*y + z*z); }
    Vector3 Normalized() const { float len = Length(); return len > 0 ? *this / len : Vector3(0,0,0); }
};

// Unity Quaternion
struct Quaternion {
    float x, y, z, w;
    Quaternion() : x(0), y(0), z(0), w(1) {}
    Quaternion(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

// Unity Transform (simplified)
struct Transform {
    void* klass;
    void* monitor;
    Vector3 position;
    Quaternion rotation;
    Vector3 localScale;
    Transform* parent;
    Transform** children;
    int childCount;
};

// Unity Rigidbody (simplified)
struct Rigidbody {
    void* klass;
    void* monitor;
    Vector3 velocity;
    Vector3 angularVelocity;
    float mass;
    bool useGravity;
    bool isKinematic;
};

// Unity Collider (simplified)
struct Collider {
    void* klass;
    void* monitor;
    bool enabled;
    Vector3 center;
    Vector3 size;
};

// Unity GameObject (simplified)
struct GameObject {
    void* klass;
    void* monitor;
    Transform* transform;
    bool activeSelf;
    bool activeInHierarchy;
    char* name;
    int layer;
    int tag;
};

// Unity Component base
struct Component {
    void* klass;
    void* monitor;
    GameObject* gameObject;
    Transform* transform;
};

// Unity MonoBehaviour base
struct MonoBehaviour : Component {
    bool enabled;
};

// Player class (from dump)
struct Player : MonoBehaviour {
    static Player* Instance;

    // Fields from dump
    void* headCollider;
    void* bodyCollider;
    Transform* leftHandFollower;
    Transform* rightHandFollower;
    Transform* rightHandTransform;
    Transform* leftHandTransform;
    Vector3 lastLeftHandPosition;
    Vector3 lastRightHandPosition;
    Vector3 lastHeadPosition;
    Rigidbody* playerRigidBody;
    int velocityHistorySize;
    float maxArmLength;
    float unStickDistance;
    float velocityLimit;
    float maxJumpSpeed;
    float jumpMultiplier;
    float minimumRaycastDistance;
    float defaultSlideFactor;
    float defaultPrecision;
    Vector3* velocityHistory;
    int velocityIndex;
    Vector3 currentVelocity;
    Vector3 denormalizedVelocityAverage;
    bool jumpHandIsLeft;
    Vector3 lastPosition;
    Vector3 rightHandOffset;
    Vector3 leftHandOffset;
    int locomotionEnabledLayers;
    bool wasLeftHandTouching;
    bool wasRightHandTouching;
    bool disableMovement;
    bool ai;
    Vector3 Home;

    // Methods
    void Teleport(Vector3 position);
    void InitializeValues();
    Vector3 CurrentLeftHandPosition();
    Vector3 CurrentRightHandPosition();
    Vector3 PositionWithOffset(Transform* transform, Vector3 offset);
    void Update();
    void Step();
    bool IterativeCollisionSphereCast(Vector3 start, float radius, Vector3 movement, float precision, Vector3* outEnd, bool singleHand);
    bool CollisionsSphereCast(Vector3 start, float radius, Vector3 movement, float precision, Vector3* outEnd, void* hitInfo);
    bool IsHandTouching(bool leftHand);
    void Turn(float degrees);
    void StoreVelocities();
};

// GunShock class (from dump)
struct GunShock : Component {
    // Fields
    GameObject* gun;
    void* key; // Key component
    float range;
    float aimRadius;
    float fuse;
    void* tick; // AudioClip
    float tickVolume;
    Vector2 tickRate;
    float tickHear;
    void* bang; // AudioClip
    float bangVolume;
    float bangHear;
    Vector3 flashColor; // Color as Vector3
    float flashIntensity;
    float flashRange;
    float flashTime;
    float deadLife;
    float deadShake;
    float respawnDelay;

    // Static fields
    static const char* GunName;
    static void* done; // HashSet
    static void* strapped; // HashSet

    // Methods
    void Awake();
    void OnRealtimeModelReplaced(void* previous, void* current);
    void Update();
    bool Pressed();
    void Fire();
    bool Along(Vector3 o, Vector3 d, Vector3 head, float* best);
    static const char* Message(const char* room, int shooter, int victim, const char* at);
    void Heard(const char* s);
    void* Run(Transform* head, void* victim, double end, void* rt);
    static double Now(void* rt);
    void Dead(void* victim);
    void* Respawn();
    void Bot(Transform* bot);
    void Shake(GameObject* copy);
    void Bang(Vector3 at);
    GameObject* Gun();
    GameObject* BotGun(Transform* bot);
    static GameObject* Find(Transform* root, const char* name);
    static GameObject* MakeGun(Transform* head);
    static void Part(Transform* parent, const char* name, Vector3 pos, Vector3 size, float tilt);
    static void* Source3D(GameObject* go, float hear);
    static void Beam(Vector3 from, Vector3 to, Vector3 color);
    static void* TickNoise();
    static void* BangNoise();
};

// Lurker class
struct Lurker : MonoBehaviour {
    void* animator;
    Transform* head;
    const char* idleState;
    const char* chargeState;
    float headTurn;
    float noticeArea;
    float noticeTime;
    float chargeChance;
    float lurkTime;
    int blockers;
    float fleeSpeed;
    float fleeMaxTime;
    float chargeSpeed;
    float catchDistance;
    void* screamSource;
    void** screams; // AudioClip array
    int state;
    float seen;
    float timer;
    Vector3 fleeDir;
    void* cam;
    Transform* eye;
    bool ready;

    void Init();
    Transform* FindHead();
    void Update();
};

// Tiho class
struct Tiho : MonoBehaviour {
    void* face; // SpriteRenderer
    void* closedEyes; // Sprite
    void* openEyes; // Sprite
    float distance;
    float size;
    float follow;
    void* shush; // AudioClip
    float shushVolume;
    void* open; // AudioClip
    float openVolume;
    bool muteWorld;
    float warnTime;
    float listenTime;
    float goneAfter;
    float loudness;
    float talkTime;
    Vector3 redTint;
    float redSaturation;
    float redContrast;
    const char* lairScene;

    static bool FakeTalk;
    static Tiho* current;

    Transform* eye;
    void* source; // AudioSource
    void* voice; // RealtimeAvatarVoice
    void* look; // ColorGrade.Look
    void* muted; // List<AudioSource>

    static bool get_Active();
    static void Attack(Tiho* settings);
    void Start();
    void OnDestroy();
    void Silence();
    Vector3 Target();
    void LateUpdate();
    void* Run();
    float Mic();
    void Show(bool eyesOpen);
    void Play(void* clip, float volume);
    void Red(bool on);
    static void* FacePlaceholder(bool eyesOpen);
};

// MimicTutor class
struct MimicTutor : MonoBehaviour {
    void* prefab; // Tutor
    void* mimic; // Mimic
    void* instance; // Tutor
    float nextRoll;

    void Awake();
    void Update();
    void Become();
};

// JesusBaby class
struct JesusBaby : MonoBehaviour {
    Vector2 every;
    int minPlayers;
    float timer;
    Vector2 fleshDistance;
    void* startSound;
    float startVolume;
    void* timerLoop;
    float timerVolume;
    void* animator;
    void* run; // AnimationClip
    void* fed; // AnimationClip
    void* idle; // AnimationClip
    float runSpeed;
    float runAnimSpeed;
    float fedTime;
    void** steps; // AudioClip array
    float stepVolume;
    float stepEvery;
    float soundDistance;
    void* eatSound;
    float eatVolume;
    float findOut;
    float lookTime;
    float endTime;
    void* alarm;
    float alarmVolume;
    float sirenSpeed;
    Vector3 sirenRed;
    Vector3 sirenBlack;
    void** corruptTextures; // Texture array
    Vector2 corruptRate;
    Vector2 glitchRate;
    Vector2 mimicRate;
    Vector2 tutorRate;
    float crashFreeze;
    bool realCrash;
    void* flesh; // Flesh
    void* plate; // FeedPlate
    void* realtime; // Realtime
};

// PlayerList class
struct PlayerList : MonoBehaviour {
    static bool Shown;
    static PlayerList* me;

    Transform* panel;
    Transform* back;
    void* text; // TextMeshPro
    void* textMat; // Material
    void* rt; // Realtime
    void* avatars; // RealtimeAvatarManager
    bool wasDown;
    bool blink;
    float nextRefresh;
    void* sb; // StringBuilder
    void* ids; // List<int>

    static void Toggle();
    void Update();
    bool Build();
    Transform* Quad(const char* name, Vector3 color, int queue);
    void Fill();
    void Swatch(Vector3 color);
};

// Realtime (Normcore)
struct Realtime : Component {
    void* Room;
    void* Avatars;
    void* Models;
    void* Connected;
    void* Connecting;
    void* Disconnected;

    static Realtime* Find();
    void* GetComponent(const char* typeName);
};

// RealtimeAvatar
struct RealtimeAvatar : Component {
    int PlayerID;
    const char* PlayerName;
    bool IsLocal;
    bool IsOwner;
    void* Model;
    Transform* Root;
    Transform* Head;
    Transform* LeftHand;
    Transform* RightHand;
    void* Voice; // RealtimeAvatarVoice
};

// RealtimeAvatarManager
struct RealtimeAvatarManager : Component {
    void* LocalAvatar; // RealtimeAvatar
    void* Avatars; // Dictionary<int, RealtimeAvatar>
    void* Realtime; // Realtime
};

// Input helpers
namespace Input {
    bool GetKey(int keyCode);
    bool GetKeyDown(int keyCode);
    bool GetKeyUp(int keyCode);
    float GetAxis(const char* axisName);
    Vector2 GetAxis2D(const char* axisName);
}

// VR Input (OVRInput)
namespace VRInput {
    float GetAxis1D(int axis1D); // PrimaryIndexTrigger
    Vector2 GetAxis2D(int axis2D); // PrimaryThumbstick
    bool GetButton(int button);
    bool GetButtonDown(int button);
    bool GetButtonUp(int button);
    bool GetTouch(int touch);
    bool GetNearTouch(int touch);
    bool GetControllerPresent(int controller);
}

// Time
namespace Time {
    float get_deltaTime();
    float get_time();
    float get_fixedDeltaTime();
    float get_realtimeSinceStartup();
}

// Physics
namespace Physics {
    bool Raycast(Vector3 origin, Vector3 direction, void* hitInfo, float maxDistance, int layerMask);
    bool SphereCast(Vector3 origin, float radius, Vector3 direction, void* hitInfo, float maxDistance, int layerMask);
    void* OverlapSphere(Vector3 position, float radius, int layerMask);
}

// SceneManager
namespace SceneManager {
    int GetActiveSceneBuildIndex();
    const char* GetActiveSceneName();
    void LoadScene(int buildIndex);
    void LoadSceneAsync(const char* sceneName);
}

// Object
namespace Object {
    void* Instantiate(void* original, Vector3 position, Quaternion rotation);
    void* Instantiate(void* original);
    void Destroy(void* obj);
    void DestroyImmediate(void* obj);
    void* FindObjectOfType(const char* typeName);
    void** FindObjectsOfType(const char* typeName);
    void DontDestroyOnLoad(void* obj);
}

// Debug
namespace Debug {
    void Log(const char* message);
    void LogError(const char* message);
    void LogWarning(const char* message);
}

// Color
struct Color {
    float r, g, b, a;
    Color() : r(1), g(1), b(1), a(1) {}
    Color(float r_, float g_, float b_, float a_ = 1) : r(r_), g(g_), b(b_), a(a_) {}
    static Color Red() { return Color(1, 0, 0, 1); }
    static Color Green() { return Color(0, 1, 0, 1); }
    static Color Blue() { return Color(0, 0, 1, 1); }
    static Color White() { return Color(1, 1, 1, 1); }
    static Color Black() { return Color(0, 0, 0, 1); }
    static Color Yellow() { return Color(1, 1, 0, 1); }
    static Color Cyan() { return Color(0, 1, 1, 1); }
    static Color Magenta() { return Color(1, 0, 1, 1); }
    uint32_t ToUInt32() const {
        return (static_cast<uint32_t>(a * 255) << 24) |
               (static_cast<uint32_t>(r * 255) << 16) |
               (static_cast<uint32_t>(g * 255) << 8) |
               static_cast<uint32_t>(b * 255);
    }
};

// Vector2
struct Vector2 {
    float x, y;
    Vector2() : x(0), y(0) {}
    Vector2(float x_, float y_) : x(x_), y(y_) {}
};