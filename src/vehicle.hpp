// SPDX-License-Identifier: MPL-2.0
#ifndef MDECK_VEHICLE_HPP
#define MDECK_VEHICLE_HPP
#include <stdio.h>
#include <string.h>
#include "core.hpp"

namespace mdeck {
namespace clear {
// Display-only. Never infer installed ECUs or write permissions from a label.
struct Vehicle {
  char series[5];
  char label[32];
  void init(const char* model = NULL) {
    series[0] = 0;
    snprintf(label, sizeof(label), "Model unknown");
    if (!model) return;
    // The SDK's coded model field can be e.g. J29-NBTEvo-0319.
    // Only display a chassis token, never arbitrary config text.
    size_t n = strcspn(model, "-");
    if (n < 3 || n > 4 || model[0] < 'A' || model[0] > 'Z') return;
    for (size_t i = 1; i < n; ++i) {
      if (model[i] < '0' || model[i] > '9') return;
    }
    memcpy(series, model, n);
    series[n] = 0;
    snprintf(label, sizeof(label), "%s", series);
  }

  static bool valid_us(const uint8_t* p, size_t n) {
    if (!p || n != 17) return false;
    // North American check digit, 49 CFR 565.15.
    static const int w[] = {8,7,6,5,4,3,2,10,0,9,8,7,6,5,4,3,2};
    static const char values[] = "12345678-12345-79-23456789";
    int total = 0;
    for (size_t i = 0; i < n; ++i) {
      int c = p[i];
      if (i == 8 && c == 'X') c = '0';
      else if (c >= 'A' && c <= 'Z') c = values[c - 'A'];
      if (c < '0' || c > '9') return false;
      total += (c - '0') * w[i];
    }
    return p[8] == "0123456789X"[total % 11];
  }

  bool resolve(const uint8_t* p, size_t n) {
    if (!valid_us(p, n)) return false;
    // US VIN descriptors and model year only. Unknown patterns stay unknown.
    // Georgia DOR 2018 assessment manual, BMW passenger cars, MY 2016/17.
    struct Match { const char *descriptor; char year; const char *series, *badge; };
    static const Match catalog[] = {
      {"WBA5A5C5",'G',"F10","528i"}, {"WBA5A7C5",'G',"F10","528i xDrive"},
      {"WBA5B1C5",'G',"F10","535i"}, {"WBA5B3C5",'G',"F10","535i xDrive"},
      {"WBAKN9C5",'G',"F10","550i"}, {"WBAKP9C5",'G',"F10","550i xDrive"},
      {"WBAJA5C3",'H',"G30","530i"}, {"WBAJA5C5",'H',"G30","530i"},
      {"WBAJA7C3",'H',"G30","530i xDrive"}, {"WBAJA7C5",'H',"G30","530i xDrive"},
      {"WBAJE5C3",'H',"G30","540i"}, {"WBAJE5C5",'H',"G30","540i"},
      {"WBAJE7C3",'H',"G30","540i xDrive"}, {"WBAJE7C5",'H',"G30","540i xDrive"}
    };
    for (const Match& m : catalog) {
      if (p[9] != m.year || memcmp(p, m.descriptor, 8)) continue;
      if (series[0] && strcmp(series, m.series)) {
        snprintf(label, sizeof(label), "Model conflict");
        return false;
      }
      snprintf(label, sizeof(label), "%s %s", m.series, m.badge);
      return true;
    }
    return false;
  }

  // Read once per session on an explicit scan. Keep only the display label.
  bool identify(Transport& bus) {
    uint8_t data[32] = {}, nrc = 0;
    size_t len = 0;
    int status = bus.read(0x60, 0xf190, data, sizeof(data), &len, &nrc);
    bool ok = status == kOk && !nrc && resolve(data, len);
    volatile uint8_t* scratch = data;
    for (size_t i = 0; i < sizeof(data); ++i) scratch[i] = 0;
    return ok;
  }
};
} // namespace clear
} // namespace mdeck
#endif
