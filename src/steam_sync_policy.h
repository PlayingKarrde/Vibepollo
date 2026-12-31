/** @file src/steam_sync_policy.h */
#pragma once

#include "config_playnite.h"
#include "steam_integration.h"

#include <nlohmann/json.hpp>
#include <vector>

namespace platf::steam::sync {
  namespace policy {
    // Which non-game catalog records are importable. Implicitly constructed
    // from the historical include-tools flag.
    struct import_filter_t {
      bool include_tools = false;
      // Non-Steam games the user added to their Steam library.
      bool include_shortcuts = false;

      import_filter_t(bool tools = false, bool shortcuts = false):
          include_tools(tools),
          include_shortcuts(shortcuts) {}
    };

    std::string canonical_steam_app_uuid(std::uint32_t app_id);
    bool is_importable(const game_t &game, import_filter_t filter = {});
    std::vector<game_t> filter_games(const std::vector<game_t> &games, const std::vector<config::id_name_t> &exclusions, import_filter_t filter = {});
    std::vector<game_t> select_games(const std::vector<game_t> &games, bool sync_all_installed, int recent_games, int recent_max_age_days, const std::vector<config::id_name_t> &exclusions = {}, import_filter_t filter = {}, std::uint64_t now = 0);
    // Reconcile only entries marked steam-managed. Existing manual and
    // Playnite entries are retained untouched. Managed shortcut entries are
    // removed when shortcuts are no longer imported. Returns whether root changed.
    bool reconcile(nlohmann::json &root, const std::vector<game_t> &games, bool remove_uninstalled = true, const std::vector<config::id_name_t> &exclusions = {}, import_filter_t filter = {}, const std::string &source = "installed");
  }  // namespace policy
}  // namespace platf::steam::sync
