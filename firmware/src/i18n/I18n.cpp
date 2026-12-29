#include "I18n.h"
#include "util/log.h"
#include "strings.h"
#include "../storage/SDCard.h"
#include "../config/defaults.h"
#include <ArduinoJson.h>
#include <SD.h>

namespace mclite {

const DefaultString DEFAULT_STRINGS[] = {
    // Setup screens
    {"no_sd_title",         "No SD Card"},
    {"no_sd_msg",           "Insert an SD card with config.json\nand reboot.\n\nUse the MCLite Config Tool to\ncreate your configuration."},
    {"setup_title",         "Setup Required"},
    {"setup_msg",           "Default config.json created on SD.\n\nUse the MCLite Config Tool to set\nidentity, contacts and channels.\nCopy config.json to SD and reboot."},
    {"config_error_title",  "Config Error"},
    {"config_error_msg",    "config.json is corrupt or invalid.\n\nUse the MCLite Config Tool to fix\nyour configuration.\nCopy config.json to SD and reboot."},

    // SOS
    {"btn_dismiss",         "Dismiss"},
    {"btn_sos_seen",        "SOS seen"},
    {"sos_alert_title",     "SOS ALERT"},
    {"sos_from",            "From: %s"},
    {"sos_ack",             "SOS acknowledged"},
    {"sos_countdown",       "Sending SOS in %d..."},
    {"sos_sent",            "SOS sent to %d recipient(s)"},
    {"sos_sent_title",      "SOS Sent"},
    {"btn_ok",              "OK"},
    {"battery_low",         "LOW BATTERY: %d%%"},

    // PIN lock
    {"pin_title",           "Enter PIN"},
    {"pin_hint",            "Enter your PIN code"},
    {"pin_wrong",           "Incorrect PIN"},
    {"pin_wait",            "Incorrect PIN - wait %ds"},
    {"pin_too_short",       "PIN must be 4-8 characters"},
    {"pin_repeat",          "Repeat PIN"},
    {"pin_mismatch",        "PINs did not match - start again"},
    {"pin_saved",           "PIN saved"},
    {"pin_cleared",         "PIN cleared"},
    {"pin_mode_reverted",   "No PIN set - using key lock"},

    // Key lock
    {"key_locked",          "Keys locked"},
    {"key_lock_hint",       "Hold trackball 1s to unlock"},
    {"key_lock_hint_watch", "Hold lower button 1s to unlock"},

    // Chat
    {"chat_placeholder",    "Type message..."},
    {"btn_send",            "SEND"},
    {"msg_too_long",        "Message too long"},
    {"msg_send_failed",     "Send failed - try again"},
    {"location_title",      "Send Location?"},
    {"btn_cancel",          "Cancel"},
    {"btn_save",            "Save"},
    {"btn_location_send",   "Send"},
    {"loc_last_known",      "Last known position"},
    {"loc_last_known_s",    "Last known position (~%ds ago)"},
    {"loc_last_known_m",    "Last known position (~%dm ago)"},
    {"loc_last_known_h",    "Last known position (~%dh ago)"},

    // Canned messages (quick replies)
    {"canned_1",            "OK"},
    {"canned_2",            "Copy"},
    {"canned_3",            "Where are you?"},
    {"canned_4",            "Please respond"},
    {"canned_5",            "En route"},
    {"canned_6",            "Stand by"},
    {"canned_7",            "Need help"},
    {"canned_8",            "All clear"},

    // Convo list
    {"no_contacts",         "No contacts configured.\nEdit config.json on SD card."},
    {"time_s",              "%ds"},
    {"time_m",              "%dm"},
    {"time_h",              "%dh"},
    {"time_d",              "%dd"},

    // Admin screen
    {"admin_title",         "Device Info"},
    {"sec_device",          "Device"},
    {"sec_radio",           "Radio"},
    {"sec_contacts",        "Contacts (%d)"},
    {"sec_channels",        "Channels (%d)"},
    {"sec_rooms",           "Rooms (%d)"},
    {"sec_display",         "Display"},
    {"sec_messaging",       "Messaging"},
    {"sec_gps",             "GPS"},
    {"sec_sound",           "Sound"},
    {"sec_battery",         "Battery"},
    {"sec_security",        "Security"},
    {"sec_licenses",        "Licenses"},
    {"sec_debug",           "Debug"},
    {"ch_util",             "Ch. Util"},
    {"ready",               "Ready"},
    {"error",               "Error"},
    {"enabled",             "Enabled"},
    {"disabled",            "Disabled"},
    {"off",                 "Off"},
    {"on",                  "On"},
    {"muted",               "Muted"},
    {"searching",           "Searching..."},
    {"gps_fix_status",      "Fix"},
    {"gps_live",            "Live"},
    {"loc_exact",           "Exact"},
    {"gps_last_known_s",    "Last known (~%ds ago)"},
    {"gps_last_known_m",    "Last known (~%dm ago)"},
    {"gps_last_known_h",    "Last known (~%dh ago)"},
    {"gps_coords",          "Coordinates"},
    {"gps_satellites",      "Satellites"},
    {"gps_coord_format",    "Coord Format"},
    {"sec_language",        "Language"},
    {"lang_current",        "Current"},
    {"lang_available",      "Available"},
    {"licenses_toggle",     "3rd-party licenses"},
    {"admin_footer",        "Edit config.json on SD card to change settings"},

    // Admin screen row labels
    {"lbl_offgrid",         "Offgrid"},
    {"lbl_firmware",        "Firmware"},
    {"lbl_vendor",          "Vendor"},
    {"lbl_built",           "Built"},
    {"lbl_device_name",     "Device Name"},
    {"lbl_language",        "Language"},
    {"lbl_public_key",      "Public Key"},
    {"lbl_frequency",       "Frequency"},
    {"lbl_sf_bw",           "SF / BW"},
    {"lbl_coding_rate",     "Coding Rate"},
    {"lbl_tx_power",        "TX Power"},
    {"lbl_scope",           "Scope"},
    {"scope_hint",          "* or #region"},
    // "Get scope from repeater" picker (issue #45)
    {"scope_from_repeater", "From repeater"},
    {"scope_pick_repeater", "Pick repeater"},
    {"scope_pick_scope",    "Pick scope"},
    {"scope_no_repeaters",  "No repeaters heard yet"},
    {"scope_unnamed_repeater", "(unnamed)"},
    {"scope_requesting",    "Requesting scopes..."},
    {"scope_req_busy",      "Radio busy, try again"},
    {"scope_req_failed",    "Request failed"},
    {"scope_req_timeout",   "No response"},
    {"scope_none_named",    "Repeater has no named regions"},
    {"lbl_path_hash",       "Path Hash"},
    {"lbl_status",          "Status"},
    {"lbl_brightness",      "Brightness"},
    {"lbl_auto_dim",        "Auto-Dim"},
    {"lbl_dim_brightness",  "Dim Brightness"},
    {"lbl_kbd_backlight",   "Kbd Brightness"},
    {"lbl_emoji",           "Emoji Picker"},
    {"lbl_color_emoji",     "Colour Emoji"},
    {"rxn_no_timestamp",    "No reactions: message has no timestamp"},
    {"lbl_menu_button",     "Menu Button"},
    {"lbl_clock_12h",       "12-Hour Clock"},
    {"lbl_battery_text",    "Battery in Top Bar"},
    {"batt_percent",        "Percent"},
    {"lbl_voltage",         "Voltage"},
    {"lbl_pin_code",        "PIN Code"},
    {"lbl_lock_mode",       "Lock Mode"},
    {"lbl_auto_lock",       "Auto-Lock"},
    {"lbl_lock_screen_off", "Screen Off if Locked"},
    {"lbl_admin_pin",       "Admin PIN"},
    {"lbl_admin_lock",      "Lock Admin"},
    {"admin_lock_action",   "Lock"},
    {"admin_need_pin",      "Set an admin PIN first"},
    {"admin_locked",        "Admin locked"},
    {"admin_unlocked",      "Admin unlocked - lock is now off"},
    {"admin_lock_title",    "Lock Admin?"},
    {"admin_lock_body",
        "Admin and every settings screen will be hidden on this device. To get back in, press 0 (T-Deck) or the side button (T-Watch) and enter the admin PIN. Forget the PIN and the only way back is editing config.json on the SD card. You will be asked for the PIN next to confirm."},
    {"pin_title_admin",     "Admin PIN"},
    {"lbl_perm_settings",   "Settings Access"},
    {"lbl_perm_convmgmt",   "Manage Conversations"},
    {"lbl_perm_companion",  "Show Companion"},
    {"perm_full",           "Full"},
    {"perm_restricted",     "Restricted"},
    {"perm_none",           "Read-only"},
    {"perm_lock_title",     "Lock this device?"},
    {"perm_lock_settings_body",
        "Settings become read-only. This device cannot undo it -- you will need to edit config.json on the SD card. A connected companion app also loses the ability to change settings."},
    {"perm_lock_convmgmt_body",
        "Contacts, channels and rooms become read-only on this device and for a connected companion app. You can turn this back on here while Settings Access stays Full."},
    {"perm_lock_companion_body",
        "The Companion group is hidden from the Admin screen. Services already running keep running. You can turn this back on here while Settings Access stays Full."},
    {"perm_lock_confirm",   "Lock"},
    {"lbl_screenshots",     "Save Screenshots"},
    {"lbl_show_memory",     "Show Memory Usage"},
    {"lbl_theme",           "Theme"},
    {"theme_dark",          "Dark"},
    {"theme_light",         "Light"},
    {"theme_amber",         "Amber"},
    {"theme_high_contrast", "High Contrast"},
    {"theme_apply_body",    "Device will reboot to apply."},
    {"lbl_boot_text",       "Boot Text"},
    {"lbl_history",         "Save History"},
    {"lbl_max_per_chat",    "Max per Chat"},
    {"lbl_max_retries",     "DM Retries"},
    {"lbl_req_telemetry",   "Request Telemetry"},
    {"lbl_telemetry_badges","Telemetry Badges"},
    {"lbl_auto_telemetry",  "Auto-refresh GPS"},
    {"lbl_gps",             "GPS"},
    {"lbl_hdop",            "HDOP"},
    {"lbl_last_known_max",  "Last Known Max"},
    {"lbl_location_advert", "Location Advert"},
    {"lbl_timezone",        "Timezone"},
    {"lbl_clock_offset",    "Clock Offset"},
    {"lbl_sound",           "Sound"},
    {"lbl_sos_keyword",     "SOS Keyword"},
    {"lbl_sos_repeat",      "SOS Repeats"},
    {"lbl_level",           "Level"},
    {"lbl_low_alert",       "Low Battery Alert"},
    {"lbl_low_alert_threshold", "Alert Threshold"},
    {"lbl_uptime",          "Uptime"},
    {"lbl_last_charged",    "Last Charged"},
    {"lbl_lock",            "Lock"},
    {"lock_key",            "Key Lock"},
    {"lock_pin",            "PIN Lock"},

    // Settings hub groups + section-screen extras
    {"grp_companion",       "Companion"},
    {"grp_conversations",   "Conversations"},
    {"grp_settings",        "Settings"},
    {"sec_contacts_t",      "Contacts"},
    {"sec_channels_t",      "Channels"},
    {"sec_rooms_t",         "Rooms"},
    {"lbl_region_preset",   "Region"},
    {"lbl_advert_interval", "Periodic Advert"},
    {"lbl_location_format", "Location Format"},
    {"lbl_canned",          "Canned Messages"},
    {"sec_canned_messages_t","Canned Messages"},
    {"sec_canned_messages", "Canned Messages (%d)"},
    {"canned_add_msg",      "Add Message"},
    {"canned_enter_msg",    "Message text"},
    {"canned_msg_empty",    "Message cannot be empty"},
    {"canned_uses_global",  "Using the global list"},
    {"lbl_allow_mute",      "Mute Chats"},
    {"lbl_show_hops",       "Show Hop Count"},
    {"lbl_share_contact",   "Share Contact"},
    {"lbl_reactions",       "Reactions"},
    {"lbl_hop_direct",      "direct"},
    {"preset_custom",       "Custom"},
    {"loc_decimal",         "Decimal"},
    {"loc_mgrs",            "MGRS"},
    {"loc_both",            "Both"},
    {"tel_battery",         "Battery"},
    {"tel_location",        "Location"},
    {"tel_both",            "Both"},

    // On-device add/remove of conversations (permissions.conversation_management)
    {"convo_add_contact",   "Add contact"},
    {"convo_add_channel",   "Add channel"},
    {"convo_add_room",      "Add room server"},
    {"convo_add_from_heard","From heard adverts"},
    {"convo_add_manual",    "Enter manually"},
    {"convo_enter_alias",   "Contact name"},
    {"convo_enter_pubkey",  "Public key (64 hex)"},
    {"convo_enter_room_name","Room name"},
    {"convo_enter_room_pass","Password (optional)"},
    {"chan_type_public",    "Public"},
    {"chan_type_hashtag",   "Hashtag"},
    {"chan_type_private",   "Private"},
    {"chan_enter_name",     "Channel name"},
    {"chan_enter_psk",      "PSK (32 hex)"},
    {"chan_psk_generate",   "Generate"},
    {"chan_public_exists",  "Public channel already exists"},
    {"chan_name_invalid",   "Invalid name"},
    {"err_bad_pubkey",      "Key must be 64 hex chars"},
    {"err_bad_psk",         "PSK must be 32 hex chars"},
    {"err_at_cap",          "Limit reached"},
    {"err_duplicate",       "Already exists"},
    {"err_save_failed",     "Save failed (SD error)"},
    {"btn_delete",          "Delete"},
    {"convo_del_title",     "Remove entry"},
    {"convo_del_confirm",   "Remove %s? Applies after reboot."},
    {"convo_reset_path",    "Reset path"},
    {"convo_reset_done",    "Path reset"},
    {"convo_set_scope",     "Set scope"},

    // Offgrid mode (tap-to-toggle on admin screen)
    {"lang_refreshed",           "Translations updated"},
    {"lbl_offgrid_preset",       "Offgrid Preset"},
    // Offgrid preset labels. "Auto" is the original behaviour; the two MeshCore
    // entries exist because the official clients disagree on the frequency (#49).
    {"og_auto",                  "Auto (433/869/918)"},
    {"og_mc_open",               "MeshCore Open 869.000"},
    {"og_mc_app",                "MeshCore app 869.945"},
    {"og_mc_433",                "MeshCore 433.000"},
    {"og_mc_918",                "MeshCore 918.000"},
    {"og_mclite_869",            "MCLite 869.000 full"},
    {"og_custom",                "Custom"},
    {"offgrid_off",              "OFF"},
    {"offgrid_on",               "ON"},
    {"offgrid_confirm_on_title", "Enable offgrid mode?"},
    {"offgrid_confirm_on_body",  "Switch to %s MHz and relay packets for other offgrid nodes. Device will reboot."},
    {"offgrid_confirm_off_title","Disable offgrid mode?"},
    {"offgrid_confirm_off_body", "Return to normal frequency (%.3f MHz). Device will reboot."},
    {"reboot_now",               "Reboot now"},

    // Firmware update (SD-card install)
    {"fw_update_title",          "Install firmware?"},
    {"fw_update_body",           "Install %s?\nCurrent: %s\nThe device will reboot."},
    {"fw_install",               "Install"},
    {"fw_installing",            "Installing...\nDo not power off"},
    {"fw_update_failed",         "Install failed"},

    // WiFi setup / auto-update
    {"wifi_setup_title",         "WiFi Setup"},
    {"wifi_scanning",            "Scanning..."},
    {"wifi_scan_empty",          "No networks found"},
    {"wifi_pick_network",        "Select a network from the list"},
    {"wifi_password",            "Password"},
    {"wifi_connecting",          "Connecting..."},
    {"wifi_connect_failed",      "Connection failed"},
    {"wifi_no_update",           "Firmware is up to date"},
    {"wifi_no_update_lang",      "Firmware is up to date - translations updated"},
    {"wifi_not_configured",      "Not configured"},
    {"wifi_off",                 "WiFi off"},
    {"wifi_connected",           "Connected: %s"},
    {"wifi_check_updates",       "Check for updates"},
    {"wifi_checking",            "Checking..."},
    {"wifi_ssid_not_found",      "Network not found"},
    {"wifi_companion",           "WiFi Companion"},
    {"lbl_auto_update",          "Auto Update"},
    {"wifi_companion_addr",      "Companion %s:5000"},
    {"wifi_companion_client",    "connected"},
    {"usb_companion",            "USB Companion"},
    {"usb_companion_addr",       "Companion: USB"},
    {"usb_companion_hint",       "Bridge the radio to a computer over USB. Serial logs pause while on."},
    {"ble_companion",            "Bluetooth Companion"},
    {"ble_companion_pin",        "Pairing PIN: %06lu"},
    {"ble_companion_advertising","Advertising..."},
    {"ble_companion_hint",       "Pair from the MeshCore app: pick this device and enter the PIN above."},
    {"wifi_ble_reboot",          "Reboot to use WiFi (Bluetooth was on)"},
    {"map_no_tiles",             "No map tiles on SD"},
    {"map_no_locations",         "No locations yet"},
    {"map_title",                "Map"},
    {"map_open",                 "Open in map"},
    {"map_shared_location",      "Shared location"},

    // Telemetry
    {"telem_title",         "Contact Info"},
    {"telem_battery",       "Battery: %.2fV (~%d%%)"},
    {"telem_location",      "Location: %s"},
    {"telem_distance",      "Distance: %s"},
    {"telem_environment",   "Environment: %s"},
    {"telem_updated",       "Updated %s ago"},
    {"telem_no_data",       "No telemetry data yet"},
    {"telem_requesting",    "Requesting..."},
    {"telem_retrying",      "Retrying..."},
    {"telem_no_response",   "No response"},
    {"telem_send_failed",   "Request failed"},
    {"telem_stale",         "(data may be outdated)"},
    {"btn_refresh",         "Refresh"},
    {"btn_close",           "Close"},
    {"btn_map",             "Map"},

    // Heard adverts
    {"heard_adverts_title", "Heard adverts"},
    {"heard_adverts_empty", "No adverts heard yet"},
    {"heard_type_chat",     "Chat"},
    {"heard_type_repeater", "Repeater"},
    {"heard_type_room",     "Room"},
    {"heard_type_sensor",   "Sensor"},
    {"heard_alias_label",   "Alias: "},
    {"heard_name_label",    "Name: "},
    {"heard_hops_label",    "Hops: "},
    {"heard_path_label",    "Path: "},
    {"heard_heard_label",   "Heard: "},
    {"heard_key_label",     "Key:"},
    {"heard_gps_fmt",       "GPS: %.5f, %.5f\n"},
    {"heard_direct",        "direct"},
    {"heard_one_hop",       "1 hop"},
    {"heard_hops_fmt",      "%d hops"},
    {"heard_aka_fmt",       "(heard: %s)"},
    {"heard_btn_save",      "Save"},
    {"heard_btn_reboot",    "Reboot now"},
    {"heard_saved_msg",     "Saved. Applies on next boot."},
    {"heard_save_failed",   "Save failed"},
    {"heard_buffer_full",   "Contact list full (32/32)"},
    {"heard_status_queued", "Queued -- applies on next boot"},
    {"heard_advert_sent",   "Advert sent"},
    {"heard_advert_sent_local", "Local advert sent"},

    // Mute / unmute chat
    {"toast_muted",         "Chat muted"},
    {"toast_unmuted",       "Chat unmuted"},

    // Share contact (re-broadcast advert)
    {"toast_shared",        "Contact shared"},
    {"toast_share_fail",    "Share failed"},

    // Screenshot (debug.screenshots)
    {"screenshot_saved",    "Screenshot saved"},
    {"screenshot_failed",   "Screenshot failed"},

    {"device_settings_title", "Device Settings"},

    {nullptr, nullptr}  // sentinel
};

I18n& I18n::instance() {
    static I18n inst;
    return inst;
}

void I18n::init(const String& langCode) {
    // Scan available translation files
    _availableLangs = "en";
    File langDir = SD.open("/mclite/lang");
    if (langDir && langDir.isDirectory()) {
        File f = langDir.openNextFile();
        while (f) {
            String name = f.name();
            f.close();
            // f.name() may return full path (e.g. "/mclite/lang/de.json")
            int lastSlash = name.lastIndexOf('/');
            if (lastSlash >= 0) name = name.substring(lastSlash + 1);
            if (name.endsWith(".json") && !name.startsWith("._")) {
                _availableLangs += ", " + name.substring(0, name.length() - 5);
            }
            f = langDir.openNextFile();
        }
        langDir.close();
    }

    if (langCode.isEmpty()) {
        _currentLang = "en";
        LOGLN("[I18n] Using English (default)");
        return;
    }

    _currentLang = langCode;

    String path = "/mclite/lang/" + langCode + ".json";
    auto& sd = SDCard::instance();

    if (!sd.isMounted() || !sd.fileExists(path.c_str())) {
        LOGF("[I18n] Translation file %s not found, using English\n", path.c_str());
        return;
    }

    String json = sd.readFile(path.c_str());
    if (json.isEmpty()) {
        LOGLN("[I18n] Empty translation file, using English");
        return;
    }

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, json);
    if (err) {
        LOGF("[I18n] Parse error: %s, using English\n", err.c_str());
        return;
    }

    JsonObject obj = doc.as<JsonObject>();

    // Staleness check: warn if this lang file predates the firmware's string set
    // (its "version" is older than defaults::LANG_VERSION), meaning some keys are
    // missing and will fall back to English. Re-export from the config tool to fix.
    int fileVer = obj["version"] | 0;
    _langFileVersion = fileVer;
    if (fileVer < (int)defaults::LANG_VERSION) {
        LOGF("[I18n] WARNING: '%s' lang file is v%d but firmware expects v%d — "
             "some strings may be missing (English fallback). Re-export the lang "
             "files from the MCLite config tool.\n",
             langCode.c_str(), fileVer, (int)defaults::LANG_VERSION);
    }

    // Measure total buffer size needed for all keys + values (single pass)
    size_t totalLen = 0;
    size_t numStrings = 0;
    bool truncated = false;
    for (JsonPair kv : obj) {
        if (!kv.value().is<const char*>()) continue;  // skip non-string (e.g. "version")
        if (numStrings >= MAX_STRINGS) { truncated = true; continue; }
        totalLen += strlen(kv.key().c_str()) + 1;
        totalLen += strlen(kv.value().as<const char*>()) + 1;
        numStrings++;
    }
    if (truncated) {
        LOGF("[I18n] WARNING: '%s' exceeds MAX_STRINGS=%d — extra keys fall back to English; raise the cap\n",
             langCode.c_str(), (int)MAX_STRINGS);
    }

    // Single allocation for all strings (avoids heap fragmentation)
    free(_jsonBuf);  // Free previous buffer if init() called again
    _count = 0;
    _jsonBuf = (char*)malloc(totalLen);
    if (!_jsonBuf) {
        LOGLN("[I18n] Out of memory for translation");
        return;
    }

    // Copy strings into our buffer (re-iterate; ArduinoJson iterators are lightweight)
    char* cursor = _jsonBuf;
    for (JsonPair kv : obj) {
        if (_count >= numStrings) break;
        if (!kv.value().is<const char*>()) continue;

        const char* k = kv.key().c_str();
        size_t kLen = strlen(k) + 1;
        memcpy(cursor, k, kLen);
        _entries[_count].key = cursor;
        cursor += kLen;

        const char* v = kv.value().as<const char*>();
        size_t vLen = strlen(v) + 1;
        memcpy(cursor, v, vLen);
        _entries[_count].value = cursor;
        cursor += vLen;

        _count++;
    }

    LOGF("[I18n] Loaded %d strings for '%s'\n", _count, langCode.c_str());
}

// Copy the next conversion specifier starting at *p (which must point at '%')
// into out, advancing p past it. "%%" is a literal percent and yields nothing.
static const char* copySpec(const char* p, char* out, size_t outLen) {
    size_t o = 0;
    if (out && outLen) out[0] = '\0';
    p++;                                   // skip '%'
    if (*p == '%') return p + 1;           // literal, not a specifier
    if (o + 1 < outLen) out[o++] = '%';
    // flags, width, precision, length modifiers, then the conversion char
    while (*p && !strchr("diouxXeEfFgGaAcspn", *p)) {
        if (o + 1 < outLen) out[o++] = *p;
        p++;
    }
    if (*p) {
        if (o + 1 < outLen) out[o++] = *p;
        p++;
    }
    if (out && outLen) out[o] = '\0';
    return p;
}

// Advance p to the next real conversion specifier, copying it into out. A literal
// "%%" consumes no argument, so it is skipped rather than compared -- a translation
// is free to write "%d%%" where English writes "%d". Returns false at end of string.
static bool nextSpec(const char*& p, char* out, size_t outLen) {
    while (true) {
        const char* pc = strchr(p, '%');
        if (!pc) { p += strlen(p); return false; }
        p = copySpec(pc, out, outLen);
        if (out[0] != '\0') return true;
    }
}

bool I18n::formatSpecsMatch(const char* a, const char* b) {
    char sa[16], sb[16];
    while (true) {
        bool ha = nextSpec(a, sa, sizeof(sa));
        bool hb = nextSpec(b, sb, sizeof(sb));
        if (!ha || !hb) return ha == hb;   // both exhausted = match
        if (strcmp(sa, sb) != 0) return false;
    }
}

const char* I18n::englishFor(const char* key) {
    for (size_t i = 0; DEFAULT_STRINGS[i].key != nullptr; i++) {
        if (strcmp(DEFAULT_STRINGS[i].key, key) == 0) return DEFAULT_STRINGS[i].en;
    }
    return nullptr;
}

const char* I18n::tf(const char* key) {
    const char* tr = t(key);
    const char* en = englishFor(key);
    if (!en || tr == en) return tr;        // unknown key, or already the default
    if (formatSpecsMatch(tr, en)) return tr;
    LOGF("[i18n] '%s' has wrong format specifiers for this firmware; using English\n", key);
    return en;
}

const char* I18n::t(const char* key) {
    // Check loaded translations first
    for (size_t i = 0; i < _count; i++) {
        if (strcmp(_entries[i].key, key) == 0) {
            return _entries[i].value;
        }
    }

    // Fall back to English defaults
    for (size_t i = 0; DEFAULT_STRINGS[i].key != nullptr; i++) {
        if (strcmp(DEFAULT_STRINGS[i].key, key) == 0) {
            return DEFAULT_STRINGS[i].en;
        }
    }

    // Key not found anywhere — return key itself
    return key;
}

}  // namespace mclite
