#include "ControlScheme.h"
#include <raylib.h>

ControlScheme& ControlScheme::Bind(Action action, int key) {
    keys[static_cast<int>(action)].push_back(key);
    return *this;
}

bool ControlScheme::IsDown(Action action) const {
    for (int key : keys[static_cast<int>(action)]) {
        if (IsKeyDown(key)) return true;
    }
    return false;
}

bool ControlScheme::IsPressed(Action action) const {
    for (int key : keys[static_cast<int>(action)]) {
        if (IsKeyPressed(key)) return true;
    }
    return false;
}

std::string ControlScheme::KeyLabel(Action action) const {
    const std::vector<int>& bound = keys[static_cast<int>(action)];
    return bound.empty() ? "-" : Settings::KeyName(bound.front());
}

ControlScheme ControlScheme::VersusPlayerOne() {
    ControlScheme scheme;
    scheme.Bind(Action::Left, KEY_LEFT)
          .Bind(Action::Right, KEY_RIGHT)
          .Bind(Action::Down, KEY_DOWN)
          .Bind(Action::Rotate, KEY_UP);
#ifdef __APPLE__
    scheme.Bind(Action::Drop, KEY_LEFT_SUPER).Bind(Action::Drop, KEY_RIGHT_SUPER);
#else
    scheme.Bind(Action::Drop, KEY_LEFT_CONTROL).Bind(Action::Drop, KEY_RIGHT_CONTROL);
#endif
    return scheme;
}

ControlScheme ControlScheme::VersusPlayerTwo() {
    ControlScheme scheme;
    scheme.Bind(Action::Left, KEY_A)
          .Bind(Action::Right, KEY_D)
          .Bind(Action::Down, KEY_S)
          .Bind(Action::Rotate, KEY_W)
          .Bind(Action::Drop, KEY_SPACE);
    return scheme;
}
