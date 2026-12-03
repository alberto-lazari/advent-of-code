#pragma once

#include <map>

std::multimap<unsigned, int> compute_sorted_occurrences();

// Don't feel like putting up a build system rn
#include "occurrences.cpp"
