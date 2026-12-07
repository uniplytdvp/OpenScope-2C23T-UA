#include "i18n.h"

typedef struct {
    const char *en;
    const char *ua;
} i18n_entry_t;

static ui_lang_t current_lang = LANG_EN;

static int i18n_strcmp(const char *a, const char *b) {
    while (*a && *a == *b) {
        ++a;
        ++b;
    }
    return (int)(unsigned char)*a - (int)(unsigned char)*b;
}

static uint8_t i18n_starts_with(const char *s, const char *prefix) {
    while (*prefix) {
        if (*s++ != *prefix++) {
            return 0;
        }
    }
    return 1;
}

static uint16_t i18n_strlen(const char *s) {
    uint16_t n = 0;
    while (s[n]) {
        ++n;
    }
    return n;
}

static uint8_t i18n_ends_with(const char *s, const char *suffix, uint16_t *prefix_len) {
    uint16_t slen = i18n_strlen(s);
    uint16_t suflen = i18n_strlen(suffix);
    if (slen < suflen) {
        return 0;
    }
    if (i18n_strcmp(s + slen - suflen, suffix) != 0) {
        return 0;
    }
    if (prefix_len) {
        *prefix_len = (uint16_t)(slen - suflen);
    }
    return 1;
}

static uint16_t i18n_append_n(char *dst, uint16_t pos, uint16_t cap, const char *src, uint16_t max_src) {
    uint16_t i = 0;
    while (i < max_src && src[i] && pos + 1u < cap) {
        dst[pos++] = src[i++];
    }
    dst[pos] = 0;
    return pos;
}

// Sorted in ascending ASCII byte order for binary search.
static const i18n_entry_t i18n_ua_table[] = {
    {"-OVER", "-ПЕРЕВ"},
    {"10 MIN", "10 ХВ"},
    {"10 min", "10 хв"},
    {"2 channels, FFT, math", "2 канали, FFT, матем."},
    {"20 MIN", "20 ХВ"},
    {"20 min", "20 хв"},
    {"30 MIN", "30 ХВ"},
    {"30 min", "30 хв"},
    {"AC Current (High)", "AC струм (висок.)"},
    {"AC Current (Low)", "AC струм (низьк.)"},
    {"AC Voltage", "AC напруга"},
    {"AMP", "АМПЛ"},
    {"AUTO", "АВТО"},
    {"AVG", "СЕР"},
    {"All", "Усі"},
    {"All settings and calibration will be lost.", "Усі налаштування та калібр. буде втрачено."},
    {"Analytical / Math", "Аналіз / Математика"},
    {"Arbitrary", "Довільний"},
    {"Auto", "Авто"},
    {"Auto Detect", "Автовибір"},
    {"Averaging", "Усереднення"},
    {"B CUR", "КУРС B"},
    {"BATTERY TOO LOW", "БАТАРЕЯ РОЗРЯДЖЕНА"},
    {"BRIGHT", "ЯСКРАВИЙ"},
    {"Backup verify error", "Помилка перевірки копії"},
    {"Baseline calibration", "Калібрування нуля"},
    {"Baseline saved.", "Нуль збережено."},
    {"Battery", "Батарея"},
    {"Beep", "Звук"},
    {"Bode plot", "Графік Боде"},
    {"Bootloader", "Завантаж."},
    {"Bootloader is read-protected", "Завантажувач захищено"},
    {"Bright", "Яскр."},
    {"CAL", "КАЛ"},
    {"CAUTION", "УВАГА"},
    {"CLOSED", "ЗАМКН."},
    {"COUP", "ВХІД"},
    {"CUR", "КУРС"},
    {"CUR OFF", "КУРС ВИМК"},
    {"CURSOR", "КУРСОР"},
    {"Cancel", "Скасувати"},
    {"Capacitance", "Ємність"},
    {"Confirm with a voltage reading", "Перевірте виміром напруги"},
    {"Continuity", "Продзвонка"},
    {"Current", "Струм"},
    {"DB CUR", "КУРС dB"},
    {"DC", "DC"},
    {"DC Current (High)", "DC струм (висок.)"},
    {"DC Current (Low)", "DC струм (низьк.)"},
    {"DC Voltage", "DC напруга"},
    {"DELTA", "ДЕЛЬТА"},
    {"DIM", "ТЬМЯНИЙ"},
    {"DMM", "МУЛЬТ"},
    {"DUTY", "ШПАР"},
    {"Delete IMG files from the PC", "Видаліть IMG файли з ПК"},
    {"Detected", "Виявлено"},
    {"Detecting", "Пошук..."},
    {"Dim", "Мін."},
    {"Diode / Continuity", "Діод / Продзвонка"},
    {"Display", "Дисплей"},
    {"Display, sound, storage", "Дисплей, звук, пам'ять"},
    {"Drive busy", "Диск зайнятий"},
    {"Drive full", "Диск заповнений"},
    {"EDGE", "ФРОНТ"},
    {"EXPORT", "ЕКСПОРТ"},
    {"Eject the USB drive on the PC first.", "Спершу вийміть USB-диск на ПК."},
    {"Exp fall", "Експ. спад"},
    {"Exp rise", "Експ. зріст"},
    {"Export", "Експорт"},
    {"Export bootloader", "Експорт завантаж."},
    {"F CUR", "КУРС F"},
    {"FACTORY", "ЗАВОД"},
    {"FALL", "СПАД"},
    {"FFT display", "Режим FFT"},
    {"FFT window", "Вікно FFT"},
    {"FILE TOO LARGE", "ФАЙЛ ЗАВЕЛИКИЙ"},
    {"FLASH WRITE FAILED", "ЗБІЙ ЗАПИСУ FLASH"},
    {"FLASHING", "ПРОШИВКА"},
    {"FM freq", "FM частота"},
    {"FM wave", "FM хвиля"},
    {"FREE", "ВІЛЬН"},
    {"FREQ", "ЧАСТ"},
    {"Factory", "Заводські"},
    {"Factory reset", "Скидання"},
    {"Fall", "Спад"},
    {"Firmware", "Прошивка"},
    {"Firmware update", "Оновлення прошивки"},
    {"Full wave", "Повна хвиля"},
    {"GAIN", "ПІДСИЛ"},
    {"GEN", "ГЕН"},
    {"Generator", "Генератор"},
    {"Ground inputs. MENU cancels.", "Замкніть входи (MENU-стоп)"},
    {"HIGH", "ВИСОКИЙ"},
    {"HIGH VOLTAGE", "ВИСОКА НАПРУГА"},
    {"HOLD", "ПАУЗА"},
    {"Half wave", "Півхвиля"},
    {"Hide traces", "Сховати графіки"},
    {"High", "Вис."},
    {"Hold 2 s to reset", "Утрим. 2 с для скид."},
    {"Invalid bootloader vectors", "Хибні вектори завантаж."},
    {"LEVEL", "РІВЕНЬ"},
    {"LIVE", "ФАЗА"},
    {"LOGO BACKUP FAILED", "ЗБІЙ КОПІЇ ЛОГО"},
    {"LOW", "НИЗЬКИЙ"},
    {"Language", "Мова"},
    {"Linear", "Лінійна"},
    {"Live Wire", "Пошук фази"},
    {"Log", "Логар."},
    {"Lorentz", "Лоренц"},
    {"Low", "Низ."},
    {"MAX", "МАКС"},
    {"MEAS", "ВИМІР"},
    {"MEDIUM", "СЕРЕДНІЙ"},
    {"MENU", "МЕНЮ"},
    {"MIN", "МІН"},
    {"MODE", "РЕЖИМ"},
    {"MOVE", "ПЕРЕМ"},
    {"Math", "Матем."},
    {"Max", "Макс"},
    {"Max hold", "Макс. утрим."},
    {"Medium", "Сер."},
    {"Menu", "Меню"},
    {"Multi-audio", "Мультиаудіо"},
    {"Multimeter", "Мультиметр"},
    {"NO FILE", "НЕМА ФАЙЛА"},
    {"NORM", "НОРМ"},
    {"NOT A FIRMWARE FILE", "НЕ ФАЙЛ ПРОШИВКИ"},
    {"No USB drive", "Немає USB-диска"},
    {"No live wire", "Нема фази"},
    {"Noise", "Шум"},
    {"None", "Немає"},
    {"Normal", "Звичайний"},
    {"Not enough free space", "Мало вільного місця"},
    {"Not saved. Check input ground.", "Не збережено. Перевірте входи."},
    {"OFF", "ВИМК"},
    {"ON", "УВІМК"},
    {"OPEN", "ОБРИВ"},
    {"OUTPUT", "ВИХІД"},
    {"OVER", "ПЕРЕВ"},
    {"Off", "Вимк"},
    {"On", "Увімк"},
    {"Operation", "Операція"},
    {"Oscilloscope", "Осцилограф"},
    {"PARAM", "ПАРАМ"},
    {"PH CUR", "КУРС ФАЗ"},
    {"PHASE", "ФАЗА"},
    {"POS", "ПОЗ"},
    {"PROBE", "ЩУП"},
    {"Peak", "Пік"},
    {"Plot", "Графік"},
    {"RANGE", "МЕЖА"},
    {"READY TO FLASH", "ГОТОВО ДО ПРОШ."},
    {"RECEIVING", "ОТРИМАННЯ"},
    {"RESET", "СКИД"},
    {"RISE", "НАРОСТ"},
    {"ROLL", "САМОП"},
    {"RUN", "ПУСК"},
    {"Rectangle", "Прямокутне"},
    {"Ref", "Опорн."},
    {"Replaces any existing backup.", "Замінить наявну резервну копію."},
    {"Reset", "Скидання"},
    {"Resistance", "Опір"},
    {"Rise", "Нарост"},
    {"Running", "Активно"},
    {"SCOPE", "ОСЦ"},
    {"SNGL", "ОДИН"},
    {"SRC", "ДЖЕР"},
    {"START", "СТАРТ"},
    {"STOP", "СТОП"},
    {"Save error", "Помилка збереження"},
    {"Saved and verified", "Збережено та перевірено"},
    {"Saved to USB drive", "Збережено на USB-диск"},
    {"Saving to USB drive", "Збереження на USB-диск"},
    {"Sawtooth", "Пилка"},
    {"Scope", "Осцил."},
    {"Screenshot", "Знімок екрана"},
    {"Screenshots and captures are kept.", "Знімки та записи збережуться."},
    {"Settings", "Налаштування"},
    {"Signal Generator", "Генератор сигналів"},
    {"Sine", "Синус"},
    {"Sinker pulse", "Імпульс"},
    {"Sleep", "Сон"},
    {"Square", "Меандр"},
    {"Start", "Старт"},
    {"Start again", "Повторити"},
    {"Start freq", "Поч. част."},
    {"Starting FPGA", "Запуск FPGA"},
    {"Step down", "Схід. вниз"},
    {"Step up", "Схід. вгору"},
    {"Steps", "Кроки"},
    {"Stop freq", "Кін. част."},
    {"Storage --", "Диск --"},
    {"Storage busy - try again", "Носій зайнятий - повторіть"},
    {"Storage write error", "Помилка запису на носій"},
    {"Sweep", "Свіп"},
    {"Sweep and modulation", "Розгортка та модуляція"},
    {"Sweep done", "Свіп заверш."},
    {"Sweep time", "Час розгорт."},
    {"T CUR", "КУРС T"},
    {"TIME", "ЧАС"},
    {"TRANSFER INCOMPLETE", "ПЕРЕДАЧА НЕ ПОВНА"},
    {"TRIG", "ТРИГ"},
    {"Temperature", "Температура"},
    {"The PC is reading it - try again", "ПК читає диск — спробуйте знову"},
    {"Too many files", "Забагато файлів"},
    {"Touch the red probe to the wire", "Торкніться черв. щупом дроту"},
    {"Triangle", "Трикут."},
    {"UPDATE ERROR", "ПОМИЛКА ОНОВЛ."},
    {"USB drive", "USB-диск"},
    {"USE HI JACK", "ГНІЗДО A / HI"},
    {"USE LO JACK", "ГНІЗДО mA / LO"},
    {"V/DIV", "В/ПОД"},
    {"VALUE", "ЗНАЧ"},
    {"VIEW", "ВИД"},
    {"Volts, ohms, current", "Вольти, оми, струм"},
    {"WAVE", "ФОРМА"},
    {"Waiting for trigger", "Очікування тригера"},
    {"Waves, sweep, CSV", "Форми, свіп, CSV"},
    {"X POS", "X ПОЗ"},
    {"Y CUR", "КУРС Y"},
    {"Y POS", "Y ПОЗ"},
    {"ZERO", "НУЛЬ"},
    {"back", "назад"},
    {"change", "зміна"},
    {"choose", "вибір"},
    {"move", "рух"},
    {"off", "вимк"},
    {"open", "відкр."},
};

static const char *i18n_lookup_exact(const char *text) {
    uint16_t lo = 0;
    uint16_t hi = (uint16_t)(sizeof(i18n_ua_table) / sizeof(i18n_ua_table[0]));
    while (lo < hi) {
        uint16_t mid = (uint16_t)(lo + (hi - lo) / 2u);
        int cmp = i18n_strcmp(i18n_ua_table[mid].en, text);
        if (cmp == 0) {
            return i18n_ua_table[mid].ua;
        }
        if (cmp < 0) {
            lo = (uint16_t)(mid + 1u);
        } else {
            hi = mid;
        }
    }
    return 0;
}

static const char *i18n_lookup_range(const char *text, uint16_t len) {
    char key[48];
    uint16_t i = 0;
    if (len == 0u || len >= sizeof(key)) {
        return 0;
    }
    while (i < len) {
        key[i] = text[i];
        ++i;
    }
    key[i] = 0;
    return i18n_lookup_exact(key);
}

#ifdef I18N_AUDIT
#include <stdio.h>
enum { I18N_AUDIT_CAP = 256 };
static char i18n_audit_seen[I18N_AUDIT_CAP][64];
static uint16_t i18n_audit_count = 0;

static uint8_t i18n_should_audit(const char *s) {
    uint8_t has_alpha = 0;
    if (!s || !s[0]) return 0;
    // Ignore pure numbers/units/symbols or short technical tags.
    for (uint16_t i = 0; s[i]; ++i) {
        uint8_t c = (uint8_t)s[i];
        if (c >= 0x80u) return 0; // already UTF-8 (unit or translated)
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            has_alpha = 1;
        }
    }
    if (!has_alpha) return 0;
    return 1;
}

static void i18n_audit_record(const char *s) {
    if (!i18n_should_audit(s)) return;
    for (uint16_t i = 0; i < i18n_audit_count; ++i) {
        if (i18n_strcmp(i18n_audit_seen[i], s) == 0) return;
    }
    if (i18n_audit_count < I18N_AUDIT_CAP) {
        i18n_append_n(i18n_audit_seen[i18n_audit_count], 0, 64, s, 63);
        ++i18n_audit_count;
    }
}

void i18n_audit_dump(void) {
    printf("I18N_AUDIT: %u untranslated strings:\n", (unsigned)i18n_audit_count);
    for (uint16_t i = 0; i < i18n_audit_count; ++i) {
        printf("  UNTRANSLATED: %s\n", i18n_audit_seen[i]);
    }
}
#endif

void i18n_set_language(ui_lang_t lang) {
    current_lang = (lang < LANG_COUNT) ? lang : LANG_EN;
}

ui_lang_t i18n_get_language(void) {
    return current_lang;
}

const char *i18n_language_name(uint8_t lang) {
    return lang == LANG_UA ? "Українська" : "English";
}

uint8_t i18n_table_is_sorted(void) {
    uint16_t n = (uint16_t)(sizeof(i18n_ua_table) / sizeof(i18n_ua_table[0]));
    for (uint16_t i = 1u; i < n; ++i) {
        if (i18n_strcmp(i18n_ua_table[i - 1u].en, i18n_ua_table[i].en) >= 0) {
            return 0;
        }
    }
    return 1;
}

const char *i18n_translate(const char *text) {
    static char dyn_buf[80];
    const char *ua;
    uint16_t prefix_len = 0;

    if (current_lang == LANG_EN || !text || !text[0]) {
        return text;
    }
    // Fast path for numbers/signs.
    if ((text[0] >= '0' && text[0] <= '9') || text[0] == '+' || text[0] == '-' || text[0] == '.') {
        // Check dynamic numeric prefixes only when text contains a space or %.
        uint8_t has_space_or_pct = 0;
        for (uint16_t i = 1; text[i]; ++i) {
            if (text[i] == ' ' || text[i] == '%') {
                has_space_or_pct = 1;
                break;
            }
        }
        if (!has_space_or_pct) {
            return text;
        }
    }

    ua = i18n_lookup_exact(text);
    if (ua) {
        return ua;
    }

    // Dynamic suffix patterns.
    if (i18n_ends_with(text, " MB free", &prefix_len)) {
        uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), text, prefix_len);
        i18n_append_n(dyn_buf, p, sizeof(dyn_buf), " МБ вільно", 64);
        return dyn_buf;
    }
    if (i18n_ends_with(text, " KB received", &prefix_len)) {
        uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), text, prefix_len);
        i18n_append_n(dyn_buf, p, sizeof(dyn_buf), " КБ отримано", 64);
        return dyn_buf;
    }
    if (i18n_ends_with(text, "% - reading and verifying", &prefix_len)) {
        uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), text, prefix_len);
        i18n_append_n(dyn_buf, p, sizeof(dyn_buf), "% - читання та перевірка", 64);
        return dyn_buf;
    }

    // Dynamic prefix patterns.
    if (i18n_starts_with(text, "Sweeping ")) {
        uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), "Свіп ", 64);
        i18n_append_n(dyn_buf, p, sizeof(dyn_buf), text + 9, 64);
        return dyn_buf;
    }
    if (i18n_starts_with(text, "Ref ")) {
        uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), "Опорн. ", 64);
        i18n_append_n(dyn_buf, p, sizeof(dyn_buf), text + 4, 64);
        return dyn_buf;
    }

    // Comma-separated summary prefix (e.g. generator card: "Sine, 3.3 V, 50%").
    for (uint16_t i = 0; text[i]; ++i) {
        if (text[i] == ',' && text[i + 1u] == ' ') {
            ua = i18n_lookup_range(text, i);
            if (ua) {
                uint16_t p = i18n_append_n(dyn_buf, 0, sizeof(dyn_buf), ua, 64);
                i18n_append_n(dyn_buf, p, sizeof(dyn_buf), text + i, 64);
                return dyn_buf;
            }
            break;
        }
    }

#ifdef I18N_AUDIT
    i18n_audit_record(text);
#endif
    return text;
}
