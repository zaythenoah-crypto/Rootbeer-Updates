#pragma once

// Kord Game - IL2CPP Offsets from dump 20261213_1116
// Unity 2022.3.21f1 - ARM64

namespace KordOffsets {

// ===== Player Class (TypeDefIndex: 8010) =====
// Base: 0x13CD000 (approx)
namespace Player {
    // Fields
    constexpr uintptr_t _instance = 0x0;
    constexpr uintptr_t headCollider = 0x20;
    constexpr uintptr_t bodyCollider = 0x28;
    constexpr uintptr_t leftHandFollower = 0x30;
    constexpr uintptr_t rightHandFollower = 0x38;
    constexpr uintptr_t rightHandTransform = 0x40;
    constexpr uintptr_t leftHandTransform = 0x48;
    constexpr uintptr_t lastLeftHandPosition = 0x50;
    constexpr uintptr_t lastRightHandPosition = 0x5C;
    constexpr uintptr_t lastHeadPosition = 0x68;
    constexpr uintptr_t playerRigidBody = 0x78;
    constexpr uintptr_t velocityHistorySize = 0x80;
    constexpr uintptr_t maxArmLength = 0x84;
    constexpr uintptr_t unStickDistance = 0x88;
    constexpr uintptr_t velocityLimit = 0x8C;
    constexpr uintptr_t maxJumpSpeed = 0x90;
    constexpr uintptr_t jumpMultiplier = 0x94;
    constexpr uintptr_t minimumRaycastDistance = 0x98;
    constexpr uintptr_t defaultSlideFactor = 0x9C;
    constexpr uintptr_t defaultPrecision = 0xA0;
    constexpr uintptr_t velocityHistory = 0xA8;
    constexpr uintptr_t velocityIndex = 0xB0;
    constexpr uintptr_t currentVelocity = 0xB4;
    constexpr uintptr_t denormalizedVelocityAverage = 0xC0;
    constexpr uintptr_t jumpHandIsLeft = 0xCC;
    constexpr uintptr_t lastPosition = 0xD0;
    constexpr uintptr_t rightHandOffset = 0xDC;
    constexpr uintptr_t leftHandOffset = 0xE8;
    constexpr uintptr_t locomotionEnabledLayers = 0xF4;
    constexpr uintptr_t wasLeftHandTouching = 0xF8;
    constexpr uintptr_t wasRightHandTouching = 0xF9;
    constexpr uintptr_t disableMovement = 0xFA;
    constexpr uintptr_t ai = 0xFB;
    constexpr uintptr_t Home_k_BackingField = 0xFC;

    // Method RVAs (Relative Virtual Addresses)
    constexpr uintptr_t get_Instance = 0x13CDD24;
    constexpr uintptr_t get_Home = 0x13CDD6C;
    constexpr uintptr_t set_Home = 0x13CDD78;
    constexpr uintptr_t Awake = 0x13CDD84;
    constexpr uintptr_t Teleport = 0x13CE048;
    constexpr uintptr_t InitializeValues = 0x13CDEC8;
    constexpr uintptr_t CurrentLeftHandPosition = 0x13CE224;
    constexpr uintptr_t CurrentRightHandPosition = 0x13CE470;
    constexpr uintptr_t PositionWithOffset = 0x13CE6BC;
    constexpr uintptr_t Update = 0x13CE73C;
    constexpr uintptr_t Step = 0x13CE74C;
    constexpr uintptr_t IterativeCollisionSphereCast = 0x13CF680;
    constexpr uintptr_t CollisionsSphereCast = 0x13CFBF0;
    constexpr uintptr_t IsHandTouching = 0x13D0134;
    constexpr uintptr_t Turn = 0x13D0148;
    constexpr uintptr_t StoreVelocities = 0x13CFAB8;
    constexpr uintptr_t ctor = 0x13D02B8;
}

// ===== GunShock Class (TypeDefIndex: 7991) =====
namespace GunShock {
    // Fields
    constexpr uintptr_t GunName = 0x0; // static
    constexpr uintptr_t Inv = 0x8; // static
    constexpr uintptr_t done = 0x18; // static
    constexpr uintptr_t strapped = 0x20; // static
    constexpr uintptr_t gun = 0x30;
    constexpr uintptr_t key = 0x38;
    constexpr uintptr_t range = 0x3C;
    constexpr uintptr_t aimRadius = 0x40;
    constexpr uintptr_t fuse = 0x44;
    constexpr uintptr_t tick = 0x48;
    constexpr uintptr_t tickVolume = 0x50;
    constexpr uintptr_t tickRate = 0x54;
    constexpr uintptr_t tickHear = 0x5C;
    constexpr uintptr_t bang = 0x60;
    constexpr uintptr_t bangVolume = 0x68;
    constexpr uintptr_t bangHear = 0x6C;
    constexpr uintptr_t flashColor = 0x70;
    constexpr uintptr_t flashIntensity = 0x80;
    constexpr uintptr_t flashRange = 0x84;
    constexpr uintptr_t flashTime = 0x88;
    constexpr uintptr_t deadLife = 0x8C;
    constexpr uintptr_t deadShake = 0x90;
    constexpr uintptr_t respawnDelay = 0x94;
    constexpr uintptr_t tickPh = 0xA8; // static
    constexpr uintptr_t bangPh = 0xB0; // static
    constexpr uintptr_t avatar = 0x98;
    constexpr uintptr_t avatars = 0xA0;
    constexpr uintptr_t seen = 0xA8;

    // Method RVAs
    constexpr uintptr_t Awake = 0x13B51CC;
    constexpr uintptr_t OnRealtimeModelReplaced = 0x13B5224;
    constexpr uintptr_t Update = 0x13B52A4;
    constexpr uintptr_t Pressed = 0x13B5834;
    constexpr uintptr_t Fire = 0x13B58E4;
    constexpr uintptr_t Along = 0x13B62A0;
    constexpr uintptr_t Message = 0x13B6770;
    constexpr uintptr_t Heard = 0x13B5354;
    constexpr uintptr_t Run = 0x13B66A8;
    constexpr uintptr_t Now = 0x13B69A0;
    constexpr uintptr_t Dead = 0x13B6A38;
    constexpr uintptr_t Respawn = 0x13B6BD4;
    constexpr uintptr_t Bot = 0x13B6C68;
    constexpr uintptr_t Shake = 0x13B6B60;
    constexpr uintptr_t Bang = 0x13B7220;
    constexpr uintptr_t Gun = 0x13B7858;
    constexpr uintptr_t BotGun = 0x13B7D64;
    constexpr uintptr_t Find = 0x13B79A8;
    constexpr uintptr_t MakeGun = 0x13B7A84;
    constexpr uintptr_t Part = 0x13B7E60;
    constexpr uintptr_t Source3D = 0x13B778C;
    constexpr uintptr_t Beam = 0x13B6418;
    constexpr uintptr_t TickNoise = 0x13B7FF0;
    constexpr uintptr_t BangNoise = 0x13B746C;
    constexpr uintptr_t ctor = 0x13B8254;
}

// ===== Lurker Class (TypeDefIndex: 7884) =====
namespace Lurker {
    // Fields
    constexpr uintptr_t animator = 0x20;
    constexpr uintptr_t head = 0x28;
    constexpr uintptr_t idleState = 0x30;
    constexpr uintptr_t chargeState = 0x38;
    constexpr uintptr_t headTurn = 0x40;
    constexpr uintptr_t noticeArea = 0x44;
    constexpr uintptr_t noticeTime = 0x48;
    constexpr uintptr_t chargeChance = 0x4C;
    constexpr uintptr_t lurkTime = 0x50;
    constexpr uintptr_t blockers = 0x54;
    constexpr uintptr_t fleeSpeed = 0x58;
    constexpr uintptr_t fleeMaxTime = 0x5C;
    constexpr uintptr_t chargeSpeed = 0x60;
    constexpr uintptr_t catchDistance = 0x64;
    constexpr uintptr_t screamSource = 0x68;
    constexpr uintptr_t screams = 0x70;
    constexpr uintptr_t state = 0x78;
    constexpr uintptr_t seen = 0x7C;
    constexpr uintptr_t timer = 0x80;
    constexpr uintptr_t fleeDir = 0x84;
    constexpr uintptr_t cam = 0x90;
    constexpr uintptr_t eye = 0x98;
    constexpr uintptr_t ready = 0xA0;

    // Method RVAs
    constexpr uintptr_t get_HeadHeight = 0x13711F0;
    constexpr uintptr_t get_HeadPos = 0x137164C;
    constexpr uintptr_t OnDrawGizmosSelected = 0x1371764;
    constexpr uintptr_t get_ChestPos = 0x1371768;
    constexpr uintptr_t Init = 0x13712A4;
    constexpr uintptr_t FindHead = 0x13717D8;
    constexpr uintptr_t Update = 0x13719E8; // from search
}

// ===== Tiho Class (TypeDefIndex: 7934) =====
namespace Tiho {
    // Fields
    constexpr uintptr_t face = 0x20;
    constexpr uintptr_t closedEyes = 0x28;
    constexpr uintptr_t openEyes = 0x30;
    constexpr uintptr_t distance = 0x38;
    constexpr uintptr_t size = 0x3C;
    constexpr uintptr_t follow = 0x40;
    constexpr uintptr_t shush = 0x48;
    constexpr uintptr_t shushVolume = 0x50;
    constexpr uintptr_t open = 0x58;
    constexpr uintptr_t openVolume = 0x60;
    constexpr uintptr_t muteWorld = 0x64;
    constexpr uintptr_t warnTime = 0x68;
    constexpr uintptr_t listenTime = 0x6C;
    constexpr uintptr_t goneAfter = 0x70;
    constexpr uintptr_t loudness = 0x74;
    constexpr uintptr_t talkTime = 0x78;
    constexpr uintptr_t redTint = 0x7C;
    constexpr uintptr_t redSaturation = 0x8C;
    constexpr uintptr_t redContrast = 0x90;
    constexpr uintptr_t lairScene = 0x98;
    constexpr uintptr_t FakeTalk = 0x0; // static
    constexpr uintptr_t current = 0x8; // static
    constexpr uintptr_t closedPh = 0x10; // static
    constexpr uintptr_t openPh = 0x18; // static
    constexpr uintptr_t shushPh = 0x20; // static
    constexpr uintptr_t openSoundPh = 0x28; // static
    constexpr uintptr_t eye = 0xA0;
    constexpr uintptr_t source = 0xA8;
    constexpr uintptr_t voice = 0xB0;
    constexpr uintptr_t look = 0xB8;
    constexpr uintptr_t muted = 0xC0;

    // Method RVAs
    constexpr uintptr_t get_Active = 0x138CE00;
    constexpr uintptr_t Attack = 0x138CE74;
    constexpr uintptr_t Start = 0x138D0B0;
    constexpr uintptr_t OnDestroy = 0x138D570;
    constexpr uintptr_t Silence = 0x138D92C;
    constexpr uintptr_t Target = 0x138D498;
    constexpr uintptr_t LateUpdate = 0x138DABC;
    constexpr uintptr_t Run = 0x138D504;
    constexpr uintptr_t Mic = 0x138DD78;
    constexpr uintptr_t Show = 0x138DF0C;
    constexpr uintptr_t Play = 0x138E434;
    constexpr uintptr_t Red = 0x138D7B4;
    constexpr uintptr_t FacePlaceholder = 0x138E090;
    constexpr uintptr_t ctor = 0x138E4D8;
}

// ===== MimicTutor Class (TypeDefIndex: 7932) =====
namespace MimicTutor {
    // Fields
    constexpr uintptr_t prefab = 0x20;
    constexpr uintptr_t mimic = 0x28;
    constexpr uintptr_t instance = 0x30;
    constexpr uintptr_t nextRoll = 0x38;

    // Method RVAs
    constexpr uintptr_t Awake = 0x138BB68;
    constexpr uintptr_t Update = 0x138BC54;
    constexpr uintptr_t Become = 0x138CD18;
    constexpr uintptr_t ctor = 0x138CDF0;
}

// ===== JesusBaby Class (TypeDefIndex: 7931) =====
namespace JesusBaby {
    // Fields
    constexpr uintptr_t every = 0x20;
    constexpr uintptr_t minPlayers = 0x28;
    constexpr uintptr_t timer = 0x2C;
    constexpr uintptr_t fleshDistance = 0x30;
    constexpr uintptr_t startSound = 0x38;
    constexpr uintptr_t startVolume = 0x40;
    constexpr uintptr_t timerLoop = 0x48;
    constexpr uintptr_t timerVolume = 0x50;
    constexpr uintptr_t animator = 0x58;
    constexpr uintptr_t run = 0x60;
    constexpr uintptr_t fed = 0x68;
    constexpr uintptr_t idle = 0x70;
    constexpr uintptr_t runSpeed = 0x78;
    constexpr uintptr_t runAnimSpeed = 0x7C;
    constexpr uintptr_t fedTime = 0x80;
    constexpr uintptr_t steps = 0x88;
    constexpr uintptr_t stepVolume = 0x90;
    constexpr uintptr_t stepEvery = 0x94;
    constexpr uintptr_t soundDistance = 0x98;
    constexpr uintptr_t eatSound = 0xA0;
    constexpr uintptr_t eatVolume = 0xA8;
    constexpr uintptr_t findOut = 0xAC;
    constexpr uintptr_t lookTime = 0xB0;
    constexpr uintptr_t endTime = 0xB4;
    constexpr uintptr_t alarm = 0xB8;
    constexpr uintptr_t alarmVolume = 0xC0;
    constexpr uintptr_t sirenSpeed = 0xC4;
    constexpr uintptr_t sirenRed = 0xC8;
    constexpr uintptr_t sirenBlack = 0xD8;
    constexpr uintptr_t corruptTextures = 0xE8;
    constexpr uintptr_t corruptRate = 0xF0;
    constexpr uintptr_t glitchRate = 0xF8;
    constexpr uintptr_t mimicRate = 0x100;
    constexpr uintptr_t tutorRate = 0x108;
    constexpr uintptr_t crashFreeze = 0x110;
    constexpr uintptr_t realCrash = 0x114;
    constexpr uintptr_t flesh = 0x118;
    constexpr uintptr_t plate = 0x120;
    constexpr uintptr_t realtime = 0x128;
}

// ===== PlayerList Class (TypeDefIndex: 8001) =====
namespace PlayerList {
    // Fields
    constexpr uintptr_t Shown_k_BackingField = 0x0; // static
    constexpr uintptr_t me = 0x8; // static
    constexpr uintptr_t panel = 0x20;
    constexpr uintptr_t back = 0x28;
    constexpr uintptr_t text = 0x30;
    constexpr uintptr_t textMat = 0x38;
    constexpr uintptr_t rt = 0x40;
    constexpr uintptr_t avatars = 0x48;
    constexpr uintptr_t wasDown = 0x50;
    constexpr uintptr_t blink = 0x51;
    constexpr uintptr_t nextRefresh = 0x54;
    constexpr uintptr_t sb = 0x58;
    constexpr uintptr_t ids = 0x60;

    // Method RVAs
    constexpr uintptr_t get_Shown = 0x13C1BFC;
    constexpr uintptr_t set_Shown = 0x13C1C44;
    constexpr uintptr_t Clear = 0x13C1C94;
    constexpr uintptr_t Make = 0x13C1D04;
    constexpr uintptr_t Toggle = 0x13C1E24;
    constexpr uintptr_t Update = 0x13C1F10;
    constexpr uintptr_t Build = 0x13C20D8;
    constexpr uintptr_t Quad = 0x13C32D4;
    constexpr uintptr_t Fill = 0x13C24E8;
    constexpr uintptr_t Swatch = 0x13C34D4;
    constexpr uintptr_t ctor = 0x13C359C;
}

// ===== Realtime / Network (Normcore) =====
namespace Realtime {
    constexpr uintptr_t get_Room = 0x383513;
    constexpr uintptr_t get_Avatars = 0x383572;
    constexpr uintptr_t GetComponent = 0x390363;
}

// ===== VersionCheck (TypeDefIndex: 8007) =====
namespace VersionCheck {
    constexpr uintptr_t Gist = 0x0; // static
    constexpr uintptr_t Url = 0x8; // static
    constexpr uintptr_t ServerUrl = 0x10; // static
    constexpr uintptr_t Timeout = 0x18; // static
    constexpr uintptr_t Done_k_BackingField = 0x0; // static
    constexpr uintptr_t Outdated_k_BackingField = 0x1; // static
    constexpr uintptr_t need = 0x8; // static

    constexpr uintptr_t get_Done = 0x13CBF54;
    constexpr uintptr_t set_Done = 0x13CBF9C;
    constexpr uintptr_t get_Outdated = 0x13CBFEC;
    constexpr uintptr_t set_Outdated = 0x13CC034;
    constexpr uintptr_t Boot = 0x13CC084;
    constexpr uintptr_t Start = 0x13CC1A4;
    constexpr uintptr_t Compare = 0x13CC224;
    constexpr uintptr_t Fix = 0x13CC5FC;
    constexpr uintptr_t Show = 0x13CC688;
    constexpr uintptr_t ctor = 0x13CCAC4;
}

// ===== NeverAlone (TypeDefIndex: 8000) =====
namespace NeverAlone {
    constexpr uintptr_t aloneTime = 0x20;
    constexpr uintptr_t maxWait = 0x28;
    constexpr uintptr_t privateWait = 0x2C;
    constexpr uintptr_t realtime = 0x30;
    constexpr uintptr_t avatars = 0x38;
    constexpr uintptr_t aloneSince = 0x40;
    constexpr uintptr_t wait = 0x44;
    constexpr uintptr_t hops = 0x48;
    constexpr uintptr_t hopping = 0x4C;
    constexpr uintptr_t hadCompany = 0x4D;
    constexpr uintptr_t roomSeen = 0x50;
    constexpr uintptr_t skip = 0x58;

    constexpr uintptr_t Hook = 0x13C119C;
    constexpr uintptr_t Loaded = 0x13C1264;
    constexpr uintptr_t Awake = 0x13C1360;
    constexpr uintptr_t Update = 0x13C13B8;
    constexpr uintptr_t Hop = 0x13C16A8;
    constexpr uintptr_t ctor = 0x13C173C;
}

// ===== Schizo (TypeDefIndex: 8003) =====
namespace Schizo {
    constexpr uintptr_t minPlayers = 0x20;
    constexpr uintptr_t every = 0x24;
    constexpr uintptr_t closeDistance = 0x2C;
    constexpr uintptr_t cueTimeout = 0x30;
    constexpr uintptr_t face = 0x38;
    constexpr uintptr_t body = 0x40;
    constexpr uintptr_t faceLoop = 0x48;
    constexpr uintptr_t faceVolume = 0x50;
    constexpr uintptr_t rollTime = 0x54;
    constexpr uintptr_t againChance = 0x58;
    constexpr uintptr_t stareTime = 0x5C;
    constexpr uintptr_t stareLoop = 0x68;
    constexpr uintptr_t stareVolume = 0x70;
    constexpr uintptr_t turnSpeed = 0x74;
    constexpr uintptr_t stareSaturation = 0x78;
    constexpr uintptr_t chargeSpeed = 0x7C;
    constexpr uintptr_t touchDistance = 0x80;
    constexpr uintptr_t maxChargeTime = 0x84;
    constexpr uintptr_t chargeLoop = 0x88;
    constexpr uintptr_t chargeVolume = 0x90;
    constexpr uintptr_t chargeTint = 0x94;
    constexpr uintptr_t chargeSaturation = 0xA4;
    constexpr uintptr_t chargeBrighter = 0xA8;
    constexpr uintptr_t loneMimicAfter = 0x90;
    constexpr uintptr_t loneMimicDistance = 0x98;
    constexpr uintptr_t loneTutorChance = 0xA0;

    constexpr uintptr_t Local_k_BackingField = 0x0; // static
    constexpr uintptr_t glitches = 0xB0;
    constexpr uintptr_t avatars = 0xB8;
    constexpr uintptr_t loop = 0xC0;
    constexpr uintptr_t stage = 0xC8;
    constexpr uintptr_t until = 0xCC;
    constexpr uintptr_t cuedAt = 0xD0;
    constexpr uintptr_t nextHide = 0xD4;
    constexpr uintptr_t masterLeft = 0xD8;
    constexpr uintptr_t gray = 0xE0;
    constexpr uintptr_t red = 0xE8;
    constexpr uintptr_t others = 0xF0;
    constexpr uintptr_t ids = 0xF8;
    constexpr uintptr_t faced = 0x100;
    constexpr uintptr_t hidden = 0x108;
    constexpr uintptr_t fakes = 0x110;
    constexpr uintptr_t deaf = 0x118;
    constexpr uintptr_t found = 0x120;

    constexpr uintptr_t get_Local = 0x13C365C;
    constexpr uintptr_t set_Local = 0x13C36A4;
    constexpr uintptr_t Awake = 0x13C36FC;
    constexpr uintptr_t OnDestroy = 0x13C3754;
    constexpr uintptr_t Cue = 0x13C3F44;
    constexpr uintptr_t Update = 0x13C3F70;
    constexpr uintptr_t Master = 0x13C4094;
    constexpr uintptr_t Run = 0x13C4400;
    constexpr uintptr_t Deafen = 0x13C5E4C;
    constexpr uintptr_t Begin = 0x13C4B2C;
    constexpr uintptr_t CanStart = 0x13C4724;
    constexpr uintptr_t Faces = 0x13C4B84;
    constexpr uintptr_t Paint = 0x13C659C;
    constexpr uintptr_t Stare = 0x13C4F24;
    constexpr uintptr_t Hide = 0x13C5448;
    constexpr uintptr_t Turn = 0x13C56F8;
    constexpr uintptr_t Charge = 0x13C5B18;
    constexpr uintptr_t End = 0x13C3838;
    constexpr uintptr_t Play = 0x13C59A4;
    constexpr uintptr_t MyHead = 0x13C6730;
    constexpr uintptr_t Others = 0x13C6270;
    constexpr uintptr_t HeadOf = 0x13C6520;
    constexpr uintptr_t FaceOf = 0x13C6624;
    constexpr uintptr_t Test = 0x13C6854;
    constexpr uintptr_t ctor = 0x13C6960;
}

// ===== TagGame (TypeDefIndex: 8004) =====
namespace TagGame {
    constexpr uintptr_t Instance_k_BackingField = 0x0; // static
    constexpr uintptr_t taggedTexture = 0x30;
    constexpr uintptr_t tagRadius = 0x38;
    constexpr uintptr_t restartDelay = 0x3C;
    constexpr uintptr_t startDelay = 0x40;
    constexpr uintptr_t tagSound = 0x48;
    constexpr uintptr_t roundEndSound = 0x50;
    constexpr uintptr_t roundStartSound = 0x58;
    constexpr uintptr_t volume = 0x60;
    constexpr uintptr_t mimicChance = 0x64;
    constexpr uintptr_t mimicLife = 0x68;
    constexpr uintptr_t hangmanPlayers = 0x70;
    constexpr uintptr_t mimicPrefab = 0x78;
    constexpr uintptr_t replacedFace = 0x80;
    constexpr uintptr_t faceTime = 0x88;
    constexpr uintptr_t deathMimicLife = 0x8C;
    constexpr uintptr_t loneMimicAfter = 0x90;
    constexpr uintptr_t loneMimicDistance = 0x98;
    constexpr uintptr_t loneTutorChance = 0xA0;

    constexpr uintptr_t Off = 0;
    constexpr uintptr_t Playing = 1;
    constexpr uintptr_t Ended = 2;
    constexpr uintptr_t avatars = 0xA8;
    constexpr uintptr_t source2D = 0xB0;
    constexpr uintptr_t players = 0xB8;
    constexpr uintptr_t Extra = 0x8; // static
    constexpr uintptr_t ids = 0xC0;
    constexpr uintptr_t fresh = 0xC8;
    constexpr uintptr_t lastRound = 0xD0;
    constexpr uintptr_t lastPhase = 0xD4;
    constexpr uintptr_t timer = 0xD8;
    constexpr uintptr_t lastHangman = 0xE0;
    constexpr uintptr_t lastReplace = 0xE8;
    constexpr uintptr_t loneAt = 0xF0;
    constexpr uintptr_t taggedAt = 0xF8;
    constexpr uintptr_t MyTaggedAt_k_BackingField = 0x100;
    constexpr uintptr_t MyTags_k_BackingField = 0x104;

    constexpr uintptr_t get_Instance = 0x13C6C4C;
    constexpr uintptr_t set_Instance = 0x13C6CA4;
    constexpr uintptr_t get_Players = 0x13C6D0C;
    constexpr uintptr_t get_Round = 0x13C6D14;
    constexpr uintptr_t get_MyTaggedAt = 0x13C6DA8;
    constexpr uintptr_t set_MyTaggedAt = 0x13C6DB0;
    constexpr uintptr_t TaggedAgo = 0x13C6DB8;
    constexpr uintptr_t get_MyTags = 0x13C6E44;
    constexpr uintptr_t set_MyTags = 0x13C6E4C;
    constexpr uintptr_t get_DoorOpen = 0x13C6E54;
    constexpr uintptr_t OpenDoor = 0x13C6EE8;
    constexpr uintptr_t get_TihoWave = 0x13C6F90;
    constexpr uintptr_t set_TihoWave = 0x13C7024;
    constexpr uintptr_t Awake = 0x13C70D0;
    constexpr uintptr_t OnRealtimeModelReplaced = 0x13C7168;
    constexpr uintptr_t OnDestroy = 0x13C71E0;
    constexpr uintptr_t IsTagged = 0x13C730C;
    constexpr uintptr_t Update = 0x13C743C;
    constexpr uintptr_t Own = 0x13C8FA4;
    constexpr uintptr_t Tagged = 0x13C8458;
    constexpr uintptr_t TryTag = 0x13C9C90;
    constexpr uintptr_t TouchedByExtra = 0x13CA084;
    constexpr uintptr_t TrySpawnMimic = 0x13C9554;
    constexpr uintptr_t TryLonelyMimic = 0x13C9868;
    constexpr uintptr_t LonelySpot = 0x13CA49C;
    constexpr uintptr_t TestLonely = 0x13CABCC;
    constexpr uintptr_t CallHangman = 0x13CAEB4;
    constexpr uintptr_t ReplaceMe = 0x13CB1D0;
    constexpr uintptr_t WatchReplace = 0x13C8B00;
    constexpr uintptr_t WatchHangman = 0x13C89A8.
    constexpr uintptr_t IsMaster = 0x13C9114.
    constexpr uintptr_t RunRound = 0x13C9274.
    constexpr uintptr_t Wait = 0x13CB740.
    constexpr uintptr_t StartRound = 0x13CB79C.
    constexpr uintptr_t Play2D = 0x13C8338.
    constexpr uintptr_t PlayTag = 0x13C86E4.
    constexpr uintptr_t ctor = 0x13CBB38.
}

// ===== Glitches (TypeDefIndex: 7970) =====
namespace Glitches {
    constexpr uintptr_t every = 0x30;
    constexpr uintptr_t aloneRate = 0x38;
    constexpr uintptr_t spriteWeight = 0x3C;
    constexpr uintptr_t sprites = 0x40;
    constexpr uintptr_t spriteAgo = 0x48;
    constexpr uintptr_t spriteSize = 0x4C;
    constexpr uintptr_t spriteLife = 0x50;
    constexpr uintptr_t altSprites = 0x58;
    constexpr uintptr_t altStartChance = 0x60;
    constexpr uintptr_t altSwapChance = 0x64;
    constexpr uintptr_t tposeWeight = 0x68;
    constexpr uintptr_t tposeLife = 0x6C;
    constexpr uintptr_t tposeSize = 0x70;
    constexpr uintptr_t tposeChance = 0x74;
    constexpr uintptr_t soundWeight = 0x78;
    constexpr uintptr_t soundLife = 0x7C;
    constexpr uintptr_t soundVolume = 0x80;
    constexpr uintptr_t soundPitch = 0x84;
    constexpr uintptr_t soundClips = 0x88;
    constexpr uintptr_t avatarWeight = 0x8C;
    constexpr uintptr_t avatarLife = 0x90;
    constexpr uintptr_t avatarSize = 0x94;
    constexpr uintptr_t avatarChance = 0x98.
    constexpr uintptr_t glitchWeight = 0x9C.
    constexpr uintptr_t glitchLife = 0xA0.
    constexpr uintptr_t glitchSize = 0xA4.
    constexpr uintptr_t glitchChance = 0xA8.

    constexpr uintptr_t Mine_k_BackingField = 0x0; // static
    constexpr uintptr_t Model = 0xB0.
    constexpr uintptr_t realtime = 0xB8.
    constexpr uintptr_t avatars = 0xC0.
    constexpr uintptr_t source2D = 0xC8.
    constexpr uintptr_t next = 0xD0.
    constexpr uintptr_t ghost = 0xD8.

    constexpr uintptr_t get_Mine = 0x13AF6A4.
    constexpr uintptr_t Awake = 0x13AF75C.
    constexpr uintptr_t OnRealtimeModelReplaced = 0x13AF8D4.
    constexpr uintptr_t OnDestroy = 0x13AF96C.
    constexpr uintptr_t Update = 0x13AFA2C.
    constexpr uintptr_t SpawnGhost = 0x13AFD9C.
    constexpr uintptr_t SpawnTPose = 0x13B012C.
    constexpr uintptr_t SpawnSound = 0x13B04C4.
    constexpr uintptr_t SpawnAvatar = 0x13B0854.
    constexpr uintptr_t SpawnGlitch = 0x13B0BF4.
    constexpr uintptr_t BindPose = 0x13B138C.
    constexpr uintptr_t ctor = 0x13B14DC.
}

// ===== ColorGrade (TypeDefIndex: 7882) =====
namespace ColorGrade {
    constexpr uintptr_t shader = 0x20.
    constexpr uintptr_t exposure = 0x28.
    constexpr uintptr_t contrast = 0x2C.
    constexpr uintptr_t saturation = 0x30.
    constexpr uintptr_t tint = 0x34.
    constexpr uintptr_t shadows = 0x44.
    constexpr uintptr_t highlights = 0x54.
    constexpr uintptr_t ExposureId = 0x0; // static
    constexpr uintptr_t ContrastId = 0x4; // static
    constexpr uintptr_t SaturationId = 0x8; // static
    constexpr uintptr_t TintId = 0xC; // static
    constexpr uintptr_t ShadowsId = 0x10; // static
    constexpr uintptr_t HighlightsId = 0x14; // static
    constexpr uintptr_t looks = 0x18; // static
    constexpr uintptr_t material = 0x68.
    constexpr uintptr_t auto_ = 0x70.

    constexpr uintptr_t Clear = 0x1370660.
    constexpr uintptr_t Add = 0x13706F8.
    constexpr uintptr_t Remove = 0x1370900.
    constexpr uintptr_t Reset = 0x1370980.
    constexpr uintptr_t Update = 0x13709D8.
    constexpr uintptr_t OnRenderImage = 0x1370AC0.
    constexpr uintptr_t OnDisable = 0x1370F8C.
    constexpr uintptr_t ctor = 0x1371018.
}

// ===== VoiceMouthMove (TypeDefIndex: 8017) =====
namespace VoiceMouthMove {
    constexpr uintptr_t mouth = 0x20.
    constexpr uintptr_t voice = 0x28.
    constexpr uintptr_t mouthSize = 0x30.

    constexpr uintptr_t Awake = 0x13D1F04.
    constexpr uintptr_t Update = 0x13D1F5C.
    constexpr uintptr_t ctor = 0x13D2008.
}

// ===== HandStepSounds (TypeDefIndex: 8009) =====
namespace HandStepSounds {
    constexpr uintptr_t defaultClips = 0x20.
    constexpr uintptr_t surfaces = 0x28.
    constexpr uintptr_t cooldown = 0x30.
    constexpr uintptr_t volume = 0x34.
    constexpr uintptr_t Instance_k_BackingField = 0x0; // static
    constexpr uintptr_t player = 0x38.
    constexpr uintptr_t leftSource = 0x40.
    constexpr uintptr_t rightSource = 0x48.
    constexpr uintptr_t leftReadyAt = 0x50.
    constexpr uintptr_t rightReadyAt = 0x54.
    constexpr uintptr_t wasLeft = 0x58.
    constexpr uintptr_t wasRight = 0x59.
    constexpr uintptr_t overlaps = 0x60.
    constexpr uintptr_t avatars = 0x68.

    constexpr uintptr_t get_Instance = 0x13CD324.
    constexpr uintptr_t set_Instance = 0x13CD36C.
    constexpr uintptr_t Awake = 0x13CD3C4.
    constexpr uintptr_t Start = 0x13CD41C.
    constexpr uintptr_t MakeSource = 0x13CD588.
    constexpr uintptr_t LateUpdate = 0x13CD610.
    constexpr uintptr_t Step = 0x13CD66C.
    constexpr uintptr_t PickClip = 0x13CD874.
    constexpr uintptr_t SurfaceAt = 0x13CD854.
    constexpr uintptr_t SurfaceUnder = 0x13CD938.
    constexpr uintptr_t SurfaceIndex = 0x13CDB24.
    constexpr uintptr_t ctor = 0x13CDC58.
}

// ===== Input System =====
namespace Input {
    constexpr uintptr_t GetKey = 0x263515;
    constexpr uintptr_t GetKeyDown = 0x263875;
    constexpr uintptr_t GetKeyUp = 0x263875;
    constexpr uintptr_t GetAxis = 0x263515;
}

// ===== KeyCode Enum (Unity) =====
enum KeyCode : int32_t {
    KeyCode_JoystickButton0 = 330, // A
    KeyCode_JoystickButton1 = 331, // B
    KeyCode_JoystickButton2 = 332, // X
    KeyCode_JoystickButton3 = 333, // Y - MENU TOGGLE
    KeyCode_JoystickButton4 = 334, // LB
    KeyCode_JoystickButton5 = 335, // RB
    KeyCode_JoystickButton6 = 336, // Back
    KeyCode_JoystickButton7 = 337, // Start
    KeyCode_JoystickButton8 = 338, // LStick
    KeyCode_JoystickButton9 = 339, // RStick
    KeyCode_JoystickButton10 = 340, // DPad Up
    KeyCode_JoystickButton11 = 341, // DPad Down
    KeyCode_JoystickButton12 = 342, // DPad Left
    KeyCode_JoystickButton13 = 343, // DPad Right
};

// ===== VR Input (Oculus Touch) =====
namespace VRInput {
    // OVRInput axes/buttons
    constexpr uintptr_t Get_OVRInput_Axis1D = 0x1; // PrimaryIndexTrigger
    constexpr uintptr_t Get_OVRInput_Axis2D = 0x2; // PrimaryThumbstick
    constexpr uintptr_t Get_OVRInput_Button = 0x3;
    constexpr uintptr_t Get_OVRInput_Touch = 0x4;
    constexpr uintptr_t Get_OVRInput_NearTouch = 0x5;

    // Button masks
    constexpr uint32_t Button_A = 1 << 0;
    constexpr uint32_t Button_B = 1 << 1;
    constexpr uint32_t Button_X = 1 << 2;
    constexpr uint32_t Button_Y = 1 << 3;
    constexpr uint32_t Button_Start = 1 << 4;
    constexpr uint32_t Button_Back = 1 << 5;
    constexpr uint32_t Button_LThumb = 1 << 6;
    constexpr uint32_t Button_RThumb = 1 << 7;
    constexpr uint32_t Button_LShoulder = 1 << 8;
    constexpr uint32_t Button_RShoulder = 1 << 9;
    constexpr uint32_t Button_Up = 1 << 10;
    constexpr uint32_t Button_Down = 1 << 11;
    constexpr uint32_t Button_Left = 1 << 12;
    constexpr uint32_t Button_Right = 1 << 13;
    constexpr uint32_t Button_LIndexTrigger = 1 << 14;
    constexpr uint32_t Button_RIndexTrigger = 1 << 15;
    constexpr uint32_t Button_LHandTrigger = 1 << 16; // Grip
    constexpr uint32_t Button_RHandTrigger = 1 << 17; // Grip
    constexpr uint32_t Button_LThumbstick = 1 << 18;
    constexpr uint32_t Button_RThumbstick = 1 << 19;
    constexpr uint32_t Touch_A = 1 << 20;
    constexpr uint32_t Touch_B = 1 << 21;
    constexpr uint32_t Touch_X = 1 << 22;
    constexpr uint32_t Touch_Y = 1 << 23;
    constexpr uint32_t Touch_LThumbstick = 1 << 24;
    constexpr uint32_t Touch_RThumbstick = 1 << 25;
    constexpr uint32_t Touch_LIndexTrigger = 1 << 26;
    constexpr uint32_t Touch_RIndexTrigger = 1 << 27;
    constexpr uint32_t Touch_LThumbRest = 1 << 28;
    constexpr uint32_t Touch_RThumbRest = 1 << 29;
}

} // namespace KordOffsets