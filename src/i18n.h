#pragma once

#include <stdint.h>

typedef enum {
    LANG_EN = 0,
    LANG_UA = 1,
    LANG_COUNT = 2,
} ui_lang_t;

void i18n_set_language(ui_lang_t lang);
ui_lang_t i18n_get_language(void);
const char *i18n_translate(const char *text);
const char *i18n_language_name(uint8_t lang);
uint8_t i18n_table_is_sorted(void);

#ifdef I18N_AUDIT
void i18n_audit_dump(void);
#endif
