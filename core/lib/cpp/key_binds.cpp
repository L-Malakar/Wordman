#include "key_binds.h"

#include <fstream>

// ---------------------------------------------------------------- defaults

sf::Keyboard::Key KeyBinds::defaultKey(Action a) {
    switch (a) {
        case Action::Up:       return sf::Keyboard::Key::Up;
        case Action::Down:     return sf::Keyboard::Key::Down;
        case Action::Left:     return sf::Keyboard::Key::Left;
        case Action::Right:    return sf::Keyboard::Key::Right;
        case Action::AltUp:    return sf::Keyboard::Key::W;
        case Action::AltDown:  return sf::Keyboard::Key::S;
        case Action::AltLeft:  return sf::Keyboard::Key::A;
        case Action::AltRight: return sf::Keyboard::Key::D;
        case Action::Pause:    return sf::Keyboard::Key::P;
        case Action::Mute:     return sf::Keyboard::Key::M;
        default:               return sf::Keyboard::Key::Unknown;
    }
}

void KeyBinds::resetDefaults() {
    for (int i = 0; i < ACTION_COUNT; ++i)
        m_keys[i] = defaultKey(static_cast<Action>(i));
}

// ------------------------------------------------------------ action names

const char* KeyBinds::actionName(Action a) {
    switch (a) {
        case Action::Up:       return "MOVE UP";
        case Action::Down:     return "MOVE DOWN";
        case Action::Left:     return "MOVE LEFT";
        case Action::Right:    return "MOVE RIGHT";
        case Action::AltUp:    return "ALT UP";
        case Action::AltDown:  return "ALT DOWN";
        case Action::AltLeft:  return "ALT LEFT";
        case Action::AltRight: return "ALT RIGHT";
        case Action::Pause:    return "PAUSE";
        case Action::Mute:     return "MUTE";
        default:               return "?";
    }
}

const char* KeyBinds::actionTag(Action a) {
    switch (a) {
        case Action::Up:       return "up";
        case Action::Down:     return "down";
        case Action::Left:     return "left";
        case Action::Right:    return "right";
        case Action::AltUp:    return "alt_up";
        case Action::AltDown:  return "alt_down";
        case Action::AltLeft:  return "alt_left";
        case Action::AltRight: return "alt_right";
        case Action::Pause:    return "pause";
        case Action::Mute:     return "mute";
        default:               return "?";
    }
}

// ------------------------------------------------------------ key names
//
// Deliberately WITHOUT Escape: it is reserved for the menus and cancels a
// rebind instead of being bindable.

const char* KeyBinds::keyName(sf::Keyboard::Key k) {
    switch (k) {
        case sf::Keyboard::Key::A: return "A";
        case sf::Keyboard::Key::B: return "B";
        case sf::Keyboard::Key::C: return "C";
        case sf::Keyboard::Key::D: return "D";
        case sf::Keyboard::Key::E: return "E";
        case sf::Keyboard::Key::F: return "F";
        case sf::Keyboard::Key::G: return "G";
        case sf::Keyboard::Key::H: return "H";
        case sf::Keyboard::Key::I: return "I";
        case sf::Keyboard::Key::J: return "J";
        case sf::Keyboard::Key::K: return "K";
        case sf::Keyboard::Key::L: return "L";
        case sf::Keyboard::Key::M: return "M";
        case sf::Keyboard::Key::N: return "N";
        case sf::Keyboard::Key::O: return "O";
        case sf::Keyboard::Key::P: return "P";
        case sf::Keyboard::Key::Q: return "Q";
        case sf::Keyboard::Key::R: return "R";
        case sf::Keyboard::Key::S: return "S";
        case sf::Keyboard::Key::T: return "T";
        case sf::Keyboard::Key::U: return "U";
        case sf::Keyboard::Key::V: return "V";
        case sf::Keyboard::Key::W: return "W";
        case sf::Keyboard::Key::X: return "X";
        case sf::Keyboard::Key::Y: return "Y";
        case sf::Keyboard::Key::Z: return "Z";
        case sf::Keyboard::Key::Num0: return "0";
        case sf::Keyboard::Key::Num1: return "1";
        case sf::Keyboard::Key::Num2: return "2";
        case sf::Keyboard::Key::Num3: return "3";
        case sf::Keyboard::Key::Num4: return "4";
        case sf::Keyboard::Key::Num5: return "5";
        case sf::Keyboard::Key::Num6: return "6";
        case sf::Keyboard::Key::Num7: return "7";
        case sf::Keyboard::Key::Num8: return "8";
        case sf::Keyboard::Key::Num9: return "9";
        case sf::Keyboard::Key::Left:   return "LEFT";
        case sf::Keyboard::Key::Right:  return "RIGHT";
        case sf::Keyboard::Key::Up:     return "UP";
        case sf::Keyboard::Key::Down:   return "DOWN";
        case sf::Keyboard::Key::Space:  return "SPACE";
        case sf::Keyboard::Key::Enter:  return "ENTER";
        case sf::Keyboard::Key::Tab:    return "TAB";
        case sf::Keyboard::Key::Backspace: return "BKSP";
        case sf::Keyboard::Key::LShift: return "LSHIFT";
        case sf::Keyboard::Key::RShift: return "RSHIFT";
        case sf::Keyboard::Key::LControl: return "LCTRL";
        case sf::Keyboard::Key::RControl: return "RCTRL";
        case sf::Keyboard::Key::LAlt:   return "LALT";
        case sf::Keyboard::Key::RAlt:   return "RALT";
        case sf::Keyboard::Key::Hyphen: return "MINUS";
        case sf::Keyboard::Key::Equal:  return "EQUAL";
        case sf::Keyboard::Key::F1:  return "F1";
        case sf::Keyboard::Key::F2:  return "F2";
        case sf::Keyboard::Key::F3:  return "F3";
        case sf::Keyboard::Key::F4:  return "F4";
        case sf::Keyboard::Key::F5:  return "F5";
        case sf::Keyboard::Key::F6:  return "F6";
        case sf::Keyboard::Key::F7:  return "F7";
        case sf::Keyboard::Key::F8:  return "F8";
        case sf::Keyboard::Key::F9:  return "F9";
        case sf::Keyboard::Key::F10: return "F10";
        case sf::Keyboard::Key::F11: return "F11";
        case sf::Keyboard::Key::F12: return "F12";
        default: return "KEY";
    }
}

sf::Keyboard::Key KeyBinds::keyFromName(const std::string& name) {
    for (int code = 0; code <= static_cast<int>(sf::Keyboard::Key::F12); ++code) {
        const sf::Keyboard::Key k = static_cast<sf::Keyboard::Key>(code);
        if (name == keyName(k)) return k;
    }
    return sf::Keyboard::Key::Unknown;
}

// ---------------------------------------------------------------- file I/O

void KeyBinds::load(const std::string& path) {
    std::ifstream f(path);
    if (!f) return;                        // no file yet: keep the defaults
    std::string line;
    while (std::getline(f, line)) {
        const size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string tag  = line.substr(0, eq);
        const std::string name = line.substr(eq + 1);
        const sf::Keyboard::Key k = keyFromName(name);
        if (k == sf::Keyboard::Key::Unknown) continue;
        for (int i = 0; i < ACTION_COUNT; ++i)
            if (tag == actionTag(static_cast<Action>(i)))
                m_keys[i] = k;
    }
}

void KeyBinds::save(const std::string& path) const {
    std::ofstream f(path);
    if (!f) return;                        // the folder always exists; never crash on a save
    for (int i = 0; i < ACTION_COUNT; ++i)
        f << actionTag(static_cast<Action>(i)) << '=' << keyName(m_keys[i]) << "\n";
}
