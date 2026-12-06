float easeSquare_Metropolis(float a) { return a * a; }

float easeInverseSquare_Metropolis(float f12) {
  return 1.0f - (1.0f - f12) * (1.0f - f12);
}
