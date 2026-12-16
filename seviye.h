// Su deposu seviye hesabı. ESP'de ve PC testinde aynı dosya kullanılır.
#pragma once
#include <cmath>

namespace seviye {

// mesafe: sensörden su yüzeyine (cm)
// bos:    sensörden depo dibine (cm)   -> %0
// dolu:   sensörden tam dolu yüzeye (cm) -> %100
// Ölçüm ya da ayar geçersizse NAN döner (HA'da "bilinmiyor" görünür).
inline float doluluk(float mesafe, float bos, float dolu) {
  if (std::isnan(mesafe) || !(bos > dolu)) return NAN;
  float yuzde = (bos - mesafe) / (bos - dolu) * 100.0f;
  if (yuzde < 0) return 0;
  if (yuzde > 100) return 100;
  return yuzde;
}

inline float litre(float yuzde, float hacim) {
  if (std::isnan(yuzde)) return NAN;
  return yuzde / 100.0f * hacim;
}

}  // namespace seviye
