#pragma once

#include <lvgl.h>
#include "StatusBar.h"
#include "ConvoListScreen.h"
#include "ChatScreen.h"
#include "AdminScreen.h"
#include "SettingsScreen.h"
#include "HeardAdvertsScreen.h"
#include "WiFiSetupScreen.h"
#include "UsbSetupScreen.h"
#include "BleSetupScreen.h"
#include "MapScreen.h"
#include "../storage/MessageStore.h"

namespace mclite {

enum class Screen {
    CONVO_LIST,
    CHAT,
    ADMIN,
    DEVICE_SETTINGS,
    HEARD_ADVERTS,
    WIFI_SETUP,
    USB_SETUP,
    BLE_SETUP
};

class UIManager {
public:
    bool init();
    void loadMainScreen();  // Switch from boot screen to main UI
    void update();  // Call from main loop (LVGL timer + status bar refresh)

    void showScreen(Screen screen);
    void showSettings(SettingsSection s);  // set the settings section, then show it
    // Open the GLOBAL canned-message list. Goes through SettingsScreen so the
    // editor target is reset — entering via showSettings(CannedMessages) directly
    // would inherit whichever conversation was edited last.
    void showGlobalCannedList();
    void openChat(const ConvoId& id);
    void goHome();

    // Firmware update: scan SD for a board-matching firmware bin and, if a
    // newer/different one is found, prompt to install it. Call once after the
    // main screen loads.
    void checkForSdFirmware();

    // WiFi auto-update: if configured + enabled, connect, check GitHub for a
    // newer release, and prompt to download+install. Call after checkForSdFirmware().
    void checkForWiFiUpdateOnBoot();
    // What a translation refresh actually did, so a caller that is ALSO about to
    // report on the firmware can compose one message instead of firing two toasts
    // where the second silently replaces the first.
    enum class LangRefresh { NotNeeded, Updated, NothingNewer };
    // Re-download the SD translations when they predate this firmware, using the
    // running version's tag. Safe to call whenever WiFi is up; no-ops unless the
    // files are actually stale, and runs at most once per boot on the automatic
    // path. Only the automatic path toasts; a manual caller owns the messaging.
    LangRefresh refreshStaleLangFiles(bool manual = false);

    // Offer a WiFi-downloaded update (used by the boot check + WiFi setup screen).
    void showWiFiInstallModal(const String& version, const String& url);

    // Called when a new message arrives (from MeshManager callback)
    void onIncomingMessage(const ConvoId& id, const Message& msg);

    // Called when an ACK is received (DM delivered)
    void onAckReceived(uint32_t packetId);
    void onMessageRepeated(uint32_t packetId, uint8_t repeaterCount);

    // Called when all retries exhausted (DM failed)
    void onMessageFailed(uint32_t packetId);

    // Send a message (from the chat UI or the WiFi companion). Sends over the
    // mesh AND records it in the store/UI, so companion-originated messages show
    // on-device too. Returns the packet ID (0 on failure).
    uint32_t handleSend(const ConvoId& id, const String& text);

    // Send a reaction wire message over the mesh WITHOUT storing it in history.
    void handleReaction(const ConvoId& id, const String& wireText);

    // Redraw the conversation list if it is the active screen. Called after a
    // companion command live-adds/edits a conversation (contact or channel) so the
    // on-device list reflects it without waiting for the 10s auto-refresh. Safe to
    // call any time — no-ops when the convo list isn't showing.
    void refreshConvoList();

    // Retry a failed DM
    void handleRetry(const ConvoId& id, const String& text, uint32_t oldPacketId);

    // Room callbacks (wired from main.cpp setupMeshCallbacks)
    void onRoomMessageReceived(size_t roomIdx, const String& roomName,
                                const uint8_t* senderPrefix /* 4 B */,
                                const String& text, uint32_t timestamp, uint8_t hops);
    void onRoomLoginResponse(size_t roomIdx, const String& roomName,
                              uint8_t status, uint8_t permissions);

    // Read-only accessors for AdminScreen Rooms section
    bool isRoomLoggedIn(size_t roomIdx) const {
        return roomIdx < MAX_ROOMS && _roomLoggedIn[roomIdx];
    }

    // Show persistent setup/error screen (blocks all interaction until reboot)
    enum SetupReason { NO_SD, NO_CONFIG, CONFIG_ERROR };
    void showSetupScreen(SetupReason reason);

    // SOS send via trackball long-press (call from main loop)
    void updateSOSHold();


    // Send SOS message to all contacts and channels
    void sendSOSToAll();

    // Battery low alert check (call from main loop, self-throttled)
    void checkBatteryAlert();

    // PIN lock
    // What the PIN overlay is asking for. The widget, backoff maths and teardown
    // are purpose-neutral; only the field compared against and the success action
    // differ. admin_pin is deliberately NOT pin_code: that unlocks the screen,
    // this unlocks the Admin hub, and one secret for both would collapse two
    // different trust levels.
    enum class PinPurpose : uint8_t { ScreenUnlock, AdminUnlock, ConfirmAdminLock };
    void showPinLock(PinPurpose purpose = PinPurpose::ScreenUnlock);
    void dismissPinLock();
    bool isLocked() const { return _isLocked; }

    // Byte budget for one outgoing message in this conversation. Channels get
    // less: MeshCore prepends "<deviceName>: " to a group post and then truncates
    // at MAX_TEXT_LEN, so the prefix has to come out of our budget.
    static size_t maxMsgBytesFor(const ConvoId& id);

    // Call from a tap handler that is about to tear down its own overlay, so the
    // rest of that press cannot leak through to whatever is revealed underneath.
    static void swallowTouchUntilRelease();

    // Key lock (lightweight input lock — no PIN required)
    void engageKeyLock();
    void disengageKeyLock();
    bool isKeyLocked() const { return _keyLocked; }
    void updateKeyLockToggle();  // Call from main loop after updatePress()

    // Telemetry modal
    void showTelemetryModal(const ConvoId& id);
    void updateTelemetryModal(const uint8_t* pubKey);
    void onTelemetryRetry(uint32_t newTimeoutMs);

    // Repeater scope-list reply (issue #45) → route to the settings scope picker.
    void onScopeListReply(const std::vector<String>& scopes) { _settingsScreen.handleScopeListReply(scopes); }

    // Map screen (opened from telemetry modal)
    void showMapScreen(const uint8_t* pubKey, double lat, double lon, const String& contactName);

    // Open the general map (own location + heard-node markers). From the GPS icon.
    void showGeneralMap();

    // Toggle Admin <-> home from the T-Deck status-bar gear (display.menu_button).
    // Re-checks admin_enabled / lock state / map here rather than trusting the
    // button's visibility, and defers the screen switch. See the .cpp for why.
    void toggleAdminFromStatusBar();

    // Open the map centered on an arbitrary coordinate (no contact). Used by the
    // tap-to-map link on a GPS coordinate in a chat message. Deferred via async.
    void openMapAt(double lat, double lon, const String& name);
    // Same, but with the node's pubKey so the map shows its real marker
    // type/name (used by the Heard Adverts per-row map button). Deferred.
    void openMapAt(const uint8_t* pubKey, double lat, double lon, const String& name);

    // Brief auto-dismissing toast on top layer. Non-modal — doesn't steal
    // focus and disappears after `durationMs` (default 1500ms).
    void showToast(const char* msg, uint32_t durationMs = 1500);

    // Modal input group helpers (used by ChatScreen GPS modal too)
    void switchToModalGroup(lv_obj_t* modalWidget);
    void restoreFromModalGroup();
    // A dialog is about to delete its input group: drop any saved reference to it.
    void forgetInputGroup(lv_group_t* g) { if (_pinPrevGroup == g) _pinPrevGroup = nullptr; }

    Screen currentScreen() const { return _currentScreen; }
    lv_group_t* inputGroup() const { return _inputGroup; }
    lv_obj_t* mainScreen() const { return _mainScreen; }

    static UIManager& instance();

private:
    UIManager() = default;
    Screen _currentScreen = Screen::CONVO_LIST;

    StatusBar           _statusBar;
    ConvoListScreen     _convoList;
    ChatScreen          _chatScreen;
    AdminScreen         _adminScreen;
    SettingsScreen _settingsScreen;
    HeardAdvertsScreen  _heardAdvertsScreen;
    WiFiSetupScreen     _wifiSetupScreen;
    UsbSetupScreen      _usbSetupScreen;
    BleSetupScreen      _bleSetupScreen;

    lv_obj_t*  _mainScreen = nullptr;
    lv_group_t* _inputGroup = nullptr;
    uint32_t  _lastStatusUpdate = 0;
    uint32_t  _lastDimCheck = 0;
    uint32_t  _lastActivity = 0;
    uint32_t  _pekLastMs = 0;       // T-Watch PEK short-press time (double-press → screenshot)
    bool      _dimmed = false;

    static constexpr uint32_t STATUS_UPDATE_MS   = 1000;
    static constexpr uint32_t CONVO_REFRESH_MS   = 10000;  // Refresh convo list every 10s
    uint32_t _lastConvoRefresh  = 0;

    // SOS alert state
    lv_obj_t* _sosMsgbox = nullptr;
    bool      _sosAboveLock = false;  // alert opened over the PIN lock, so it is answerable as is
    ConvoId   _sosConvoId{ConvoId::DM, ""};
    bool      _sosIsDM = false;
    int       _sosContactIndex = -1;
    String    _sosAlertText;  // Persist for LVGL label lifetime

    bool checkSOS(const ConvoId& id, const Message& msg);
    void showSOSAlert(const ConvoId& id, const Message& msg);
    void dismissSOSAlert(bool sendReply);

    // Trackball hold thresholds (shared between key lock and SOS)
    static constexpr uint32_t KEY_LOCK_HOLD_MS = 1000;  // Key lock toggle after 1s
    static constexpr uint32_t SOS_HOLD_SHOW_MS = 2000;  // Show SOS countdown after 2s
    static constexpr uint32_t SOS_HOLD_SEND_MS = 6000;  // Send SOS after 6s total
    lv_obj_t* _sosCountdownLabel = nullptr;
    bool      _sosCountdownActive = false;
    bool      _sosSentThisHold = false;

    // Battery low alert state
    bool     _batteryAlertSent = false;
    uint32_t _lastBatteryCheck = 0;
    static constexpr uint32_t BATTERY_CHECK_MS = 30000;  // Check every 30s

    // PIN lock state
    bool       _langRefreshTried = false;  // one lang re-download attempt per boot
    bool       _isLocked = false;
    lv_obj_t*  _pinOverlay  = nullptr;
    lv_obj_t*  _pinDots     = nullptr;
    lv_obj_t*  _pinStatus   = nullptr;
    // On-screen keypad, built only on boards with no physical keyboard. Child of
    // _pinOverlay, so it dies with it; the pointer is just cleared on teardown.
    lv_obj_t*  _pinKeypad   = nullptr;
    lv_group_t* _pinGroup   = nullptr;
    lv_group_t* _pinPrevGroup = nullptr;  // group input was on before the overlay
    String    _pinBuffer;
    // Failed-PIN backoff. Deliberately RAM-only: anyone who can power-cycle to
    // clear it can equally pull the externally-accessible SD card and read
    // security.pin_code, which is stored in plaintext. Persisting would defend
    // against nobody while costing an SD write per wrong guess and risking a
    // longer lockout on a device someone may need in an emergency. SOS is
    // unaffected either way -- updateSOSHold() runs regardless of _isLocked.
    uint8_t   _pinFails    = 0;   // consecutive wrong entries
    uint32_t  _pinWaitUntil = 0;  // millis() before which ENTER is ignored (0 = free)
    uint8_t   _pinWaitShown = 0;  // last countdown second rendered, to avoid relabel churn
    // Admin-PIN failures are counted separately: someone fumbling the admin PIN
    // must not delay the owner unlocking their own screen.
    uint8_t   _adminFails    = 0;
    uint32_t  _adminWaitUntil = 0;
    PinPurpose _pinPurpose   = PinPurpose::ScreenUnlock;
    PinPurpose _pinPendingAction = PinPurpose::ScreenUnlock;  // action for finishPinUnlock()
    void finishPinUnlock();   // deferred teardown + follow-up action
    uint32_t  pinWaitRemaining() const;   // seconds left, 0 if not waiting
    void onPinKey(uint32_t key);
    static void pinKeyCb(lv_event_t* e);
    static void pinKeypadCb(lv_event_t* e);   // on-screen keypad -> onPinKey
    static void pinCancelCb(lv_event_t* e);   // touch Cancel on the admin prompts
    void checkWake();  // Wake display on any input while dimmed
    void wakeDisplay();        // Restore brightness if dimmed; restarts the dim timer
    void turnDisplayOff();     // Fully dark, whatever dim_brightness says
    // security.lock_screen_off is on and the screen is locked: ordinary input must
    // neither light the display nor keep it lit. The 1s hold, the SOS countdown and
    // incoming alerts/messages still do.
    bool lockKeepsDark() const;
    // lock_screen_off's own dim rules (fully off, and a timeout even with auto-dim
    // off): while locked, and while an SOS alert waits, since that may have lit the
    // display in a pocket.
    bool lockDimRules() const;
    bool screenLocked() const;   // key lock or screen PIN, not an admin PIN prompt

    // Key lock state
    bool       _keyLocked = false;
    bool       _keyLockActioned = false; // Already triggered lock/unlock for current hold
    lv_obj_t*  _keyLockOverlay = nullptr;
    void showKeyLockOverlay();
    void hideKeyLockOverlay();

    // Setup screen (NO_SD / NO_CONFIG / CONFIG_ERROR) takes over the display.
    // Auto-dim still applies (battery save), but auto-lock is suppressed —
    // user needs to recover the device, not be locked out.
    bool       _inSetupMode = false;

    // Modal input group — isolates trackball/keyboard to modal while open
    lv_group_t* _modalGroup = nullptr;

    // Firmware-update (SD install) modal state
    lv_obj_t* _fwBar = nullptr;            // progress bar during install
    String    _fwPath;                     // SD path of the bin being offered (SD install)
    String    _fwUrl;                      // download URL (WiFi install; empty = SD install)
    String    _fwVersion;                  // its parsed version
    bool      _fwPromptDismissed = false;  // don't re-prompt after Abort this session
    void showFirmwareInstallModal(const String& path, const String& version);
    void buildFwInstallModal();            // shared modal builder (uses _fwVersion)
    void doFirmwareInstall();
    static void fwProgressCb(uint8_t percent, void* user);          // flash phase
    static void fwDownloadProgressCb(uint8_t percent, void* user);  // download phase (WiFi)

    // Telemetry modal state
    lv_obj_t*   _telemMsgbox = nullptr;
    String      _telemText;
    String      _telemContactId;
    uint32_t    _telemTimeout = 0;
    bool        _telemPending = false;
    bool        _telemHasMap = false;  // tracks whether the Map button is shown (rebuild on change)

    void dismissTelemetryModal();
    void refreshChatHeaderButtons(bool evalShare = true);  // map always; share (SD-backed) skipped on the 1Hz tick
    bool evalCanMap(const uint8_t* pubKey) const;
    void buildTelemetryMsgbox(bool canMap);  // (re)creates the modal
    void onTelemModalChoice(lv_obj_t* dlg, int idx);

    // Map screen state
    MapScreen _mapScreen;
    double    _pendingMapLat = 0.0;
    double    _pendingMapLon = 0.0;
    String    _pendingMapName;
    uint8_t   _pendingMapKey[32] = {0};
    bool      _pendingMapHasKey = false;  // false = center on coord only (no contact marker)
    static void openMapAsync(void* user);
    static void openGeneralMapAsync(void* user);
    static void toggleAdminAsync(void* user);

    // ─── Room state (decisions #14, #15 from room-server-plan.md) ───
    static constexpr size_t MAX_ROOMS = 8;
    bool          _roomLoggedIn[MAX_ROOMS]       = {};   // RESP_SERVER_LOGIN_OK observed this session
    uint8_t       _loginAttempt[MAX_ROOMS]       = {};   // exponential-backoff counter for boot login retry
    unsigned long _nextLoginAttemptMs[MAX_ROOMS] = {};   // when next boot retry is allowed
    unsigned long _lastLoginMs[MAX_ROOMS]        = {};   // last loginRoom() fire (any path)
    unsigned long _lastRoomMsgMs[MAX_ROOMS]      = {};   // last received signed-room msg per room

    void roomLoginTick();              // backoff retry on not-logged-in rooms (boot path)
    void roomChatOpenRelogin(size_t roomIdx);   // decision #14: re-login on ROOM ChatScreen open
    void roomSilenceTick(size_t roomIdx);       // decision #15: silence-triggered re-login while ROOM chat foreground
};

}  // namespace mclite
