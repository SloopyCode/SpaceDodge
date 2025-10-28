#include "glb_vars.h"
#include "resources/LANG/general.h"
// lang strings
typedef struct {
    char start_text[16];
    char quit_text[16];
    char score_text[16];
    char lang_text[8];
    char language_text[16];
    char died_text[16];
    char title[16];
    char version[8];
} lang_strings_t;

lang_strings_t lang;
int current_language = 0; // 0 = English and 1 = German and more....

// string functions like in stdlib
int str_len(const char* str) {
    int len = 0;
    while (str[len]) len++;
    return len;
}

void str_copy(char* dest, const char* src) {
    int i = 0;
    while (src[i]) {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int str_compare(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] && str2[i]) {
        if (str1[i] != str2[i]) return 0;
        i++;
    }
    return str1[i] == str2[i];
}

void load_general_strings(void) {
    // general strings are for words/texts which have no translaton
    str_copy(lang.title, TITLE);
    str_copy(lang.version, VERSION);
}

void load_language_strings(int lang_id) {
    current_language = lang_id;

    // load general always
    load_general_strings();

    //specific language
    //
    // TODO:
    // better language selector because this is too big and unreadable
    //

    if (lang_id == 0) {
        #ifdef START_TEXT
        #undef START_TEXT
        #undef QUIT_TEXT
        #undef SCORE_TEXT
        #undef LANG_NAME
        #undef LANGUAGE_TEXT
        #undef DIED_TEXT
        #endif

        #include "resources/LANG/en_us.h"

        str_copy(lang.start_text, START_TEXT);
        str_copy(lang.quit_text, QUIT_TEXT);
        str_copy(lang.score_text, SCORE_TEXT);
        str_copy(lang.lang_text, LANG_NAME);
        str_copy(lang.language_text, LANGUAGE_TEXT);
        str_copy(lang.died_text, DIED_TEXT);

    } else if (lang_id == 1) {
        #ifdef START_TEXT
        #undef START_TEXT
        #undef QUIT_TEXT
        #undef SCORE_TEXT
        #undef LANG_NAME
        #undef LANGUAGE_TEXT
        #undef DIED_TEXT
        #endif

        #include "resources/LANG/de_de.h"

        str_copy(lang.start_text, START_TEXT);
        str_copy(lang.quit_text, QUIT_TEXT);
        str_copy(lang.score_text, SCORE_TEXT);
        str_copy(lang.lang_text, LANG_NAME);
        str_copy(lang.language_text, LANGUAGE_TEXT);
        str_copy(lang.died_text, DIED_TEXT);
    } else if (lang_id == 2) {
        #ifdef START_TEXT
        #undef START_TEXT
        #undef QUIT_TEXT
        #undef SCORE_TEXT
        #undef LANG_NAME
        #undef LANGUAGE_TEXT
        #undef DIED_TEXT
        #endif

        #include "resources/LANG/fr_fr.h"

        str_copy(lang.start_text, START_TEXT);
        str_copy(lang.quit_text, QUIT_TEXT);
        str_copy(lang.score_text, SCORE_TEXT);
        str_copy(lang.lang_text, LANG_NAME);
        str_copy(lang.language_text, LANGUAGE_TEXT);
        str_copy(lang.died_text, DIED_TEXT);
    }

}

void init_language_system(void) {
    load_language_strings(0); // 0 = default (English)
}

char* get_text(const char* key) {
    if (str_compare(key, "START_TEXT")) return lang.start_text;
    if (str_compare(key, "QUIT_TEXT")) return lang.quit_text;
    if (str_compare(key, "SCORE_TEXT")) return lang.score_text;
    if (str_compare(key, "LANG_NAME")) return lang.lang_text;
    if (str_compare(key, "LANGUAGE_TEXT")) return lang.language_text;
    if (str_compare(key, "DIED_TEXT")) return lang.died_text;
    if (str_compare(key, "TITLE")) return lang.title;
    if (str_compare(key, "VERSION")) return lang.version;
    return "ERROR"; // Fallback
}

int get_current_language(void) {
    return current_language;
}

void set_language(int lang_id) {
    load_language_strings(lang_id);
}
