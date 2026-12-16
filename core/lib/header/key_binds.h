#pragma once
#include <SFML/Window/Keyboard.hpp>
#include <string>

// The player's keyboard bindings. Every action has one primary key; the four
// steering actions also have an alternate one (WASD by default). Saved in
// main/Data/User_data/keys.txt so the chosen keys survive a restart.
class KeyBinds {
public:
    enum class Action { Up, Down, Left, Right, AltUp, AltDown, AltLeft, AltRight, Pause, Mute, Count };
    static constexpr int ACTION_COUNT = static_cast<int>(Action::Count);

    KeyBinds() { resetDefaults(); }

    void load(const std::string& path);                 // missing file = defaults
    void save(const std::string& path) const;

    sf::Keyboard::Key key(Action a) const { return m_keys[static_cast<int>(a)]; }
    bool is(Action a, sf::Keyboard::Key k) const { return key(a) == k; }
    void set(Action a, sf::Keyboard::Key k) { m_keys[static_cast<int>(a)] = k; }

    void resetDefaults();                               // arrows, WASD, P, M
    static sf::Keyboard::Key defaultKey(Action a);      // the built-in key of one action
    bool isDefault(Action a) const { return key(a) == defaultKey(a); }   // for the per-row reset arrows

    static const char* actionName(Action a);            // "MOVE UP", for the menu buttons
    static const char* actionTag(Action a);             // "up", for the keys file
    static const char* keyName(sf::Keyboard::Key k);    // "LEFT", "W", "P", "F11"
    static sf::Keyboard::Key keyFromName(const std::string& name);   // Unknown if not a known name

private:
    sf::Keyboard::Key m_keys[ACTION_COUNT];
};
