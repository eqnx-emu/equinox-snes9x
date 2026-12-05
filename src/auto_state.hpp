#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <vector>

// The state written on exit, from which the game goes on the next time. It is tied to
// the battery save (or memory card) that was there: once another session changes that
// one, going back to the state would undo it.

// Identifies the contents of a save file; a missing file has its own value.
uint64_t saveFileId(const std::string& path);

std::vector<uint8_t> packAutoState(std::span<const uint8_t> state, uint64_t saveId);
// The state, unless the file is damaged or goes with another save.
std::optional<std::vector<uint8_t>> unpackAutoState(std::span<const uint8_t> file, uint64_t saveId);
