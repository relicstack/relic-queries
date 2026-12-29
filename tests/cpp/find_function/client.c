// The caller and the definition see different parameter names and qualifiers.
int score(const int points);
int use_score(void) { return score(3); }
