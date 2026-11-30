#include "engine/game/00/game_00.h"

MATCH void Scene_DispatchObject(Actor* record) {
    g_SceneObjects[record->callback_index](record, &g_SceneEventFlags);
}
