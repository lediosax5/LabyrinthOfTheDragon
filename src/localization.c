#pragma bank 1

#define LOCALIZATION_IMPLEMENTATION
#include "strings.h"

Language current_language = LANGUAGE_ENGLISH;

void localization_set_language(Language language) BANKED {
  current_language = language;
}

const char *localization_get(StringId id) BANKED {
  static const char *const english_strings[] = {
#define LOCALIZED_STRING_EN(id, en, es) en,
#include "localized_strings.inc"
#undef LOCALIZED_STRING_EN
  };
  static const char *const spanish_strings[] = {
#define LOCALIZED_STRING_ES(id, en, es) es,
#include "localized_strings.inc"
#undef LOCALIZED_STRING_ES
  };

  if (id >= STR_COUNT)
    return english_strings[0];

  return (current_language == LANGUAGE_SPANISH)
    ? spanish_strings[id]
    : english_strings[id];
}
