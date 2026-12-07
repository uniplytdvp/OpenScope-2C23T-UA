#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "../src/gfx.c"

uint8_t lcd_collecting(void) { return 0; }
void lcd_mark_dirty(uint16_t x, uint16_t y, uint16_t w, uint16_t h) {
    (void)x; (void)y; (void)w; (void)h;
}
void lcd_pixel(int16_t x, int16_t y, uint16_t color) {
    (void)x; (void)y; (void)color;
}
void lcd_rect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color) {
    (void)x; (void)y; (void)w; (void)h; (void)color;
}

static void test_translations(void) {
    assert(i18n_table_is_sorted());

    i18n_set_language(LANG_EN);
    assert(i18n_get_language() == LANG_EN);
    assert(strcmp(i18n_translate("DC Voltage"), "DC Voltage") == 0);
    assert(strcmp(i18n_translate("7.2 MB free"), "7.2 MB free") == 0);
    assert(strcmp(i18n_language_name(LANG_EN), "English") == 0);
    assert(strcmp(i18n_language_name(LANG_UA), "Українська") == 0);

    i18n_set_language(LANG_UA);
    assert(i18n_get_language() == LANG_UA);
    assert(strcmp(i18n_translate("DC Voltage"), "DC напруга") == 0);
    assert(strcmp(i18n_translate("Auto Detect"), "Автовибір") == 0);
    assert(strcmp(i18n_translate("Settings"), "Налаштування") == 0);
    assert(strcmp(i18n_translate("Language"), "Мова") == 0);
    assert(strcmp(i18n_translate("MIN"), "МІН") == 0);
    assert(strcmp(i18n_translate("AVG"), "СЕР") == 0);
    assert(strcmp(i18n_translate("MAX"), "МАКС") == 0);
    assert(strcmp(i18n_translate("7.2 MB free"), "7.2 МБ вільно") == 0);
    assert(strcmp(i18n_translate("128 KB received"), "128 КБ отримано") == 0);
    assert(strcmp(i18n_translate("62% - reading and verifying"), "62% - читання та перевірка") == 0);
    assert(strcmp(i18n_translate("Sweeping 5 / 40"), "Свіп 5 / 40") == 0);
    assert(strcmp(i18n_translate("Ref 0998"), "Опорн. 0998") == 0);
    assert(strcmp(i18n_translate("Sine, 3.3 V, 50%"), "Синус, 3.3 V, 50%") == 0);
    assert(strcmp(i18n_translate("12.34"), "12.34") == 0);

    // Language should reset to EN for downstream tests if needed.
    i18n_set_language(LANG_EN);
}

static void test_cyrillic_glyphs(void) {
    static const char *const ua_chars[] = {
        "А", "Б", "В", "Г", "Ґ", "Д", "Е", "Є", "Ж", "З", "И",
        "І", "Ї", "Й", "К", "Л", "М", "Н", "О", "П", "Р", "С",
        "Т", "У", "Ф", "Х", "Ц", "Ч", "Ш", "Щ", "Ь", "Ю", "Я",
        "а", "б", "в", "г", "ґ", "д", "е", "є", "ж", "з", "и",
        "і", "ї", "й", "к", "л", "м", "н", "о", "п", "р", "с",
        "т", "у", "ф", "х", "ц", "ч", "ш", "щ", "ь", "ю", "я",
    };
    static const lcd_font_t *const fonts[] = {&font_large, &font_medium, &font_small};

    for (unsigned f = 0; f < sizeof(fonts) / sizeof(fonts[0]); ++f) {
        const lcd_glyph_t *q = find_glyph(fonts[f], '?');
        for (unsigned i = 0; i < sizeof(ua_chars) / sizeof(ua_chars[0]); ++i) {
            const char *s = ua_chars[i];
            uint16_t cp = utf8_next(&s);
            const lcd_glyph_t *g = find_glyph(fonts[f], cp);
            assert(g != NULL);
            if (q) {
                assert(g != q);
            }
        }
    }
    assert(find_glyph(&font_icons, 0xE022u) != NULL);
}

int main(void) {
    test_translations();
    test_cyrillic_glyphs();
    puts("i18n: sorted table, EN/UA translations and all 66 Cyrillic glyphs passed");
    return 0;
}
