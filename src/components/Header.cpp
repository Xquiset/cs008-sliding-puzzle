//
// Created by sk8er on 10/13/2026.
//

#include "Header.h"

Header::Header() {
    _bg.setEnabled(false);
    Header::onThemeApplied(ml::ThemeManager::get());
}

Header::Header(const std::string &label) : Header() {
    _label.setString(label);
}

ml::Rectangle &Header::getBackground() {
    return _bg;
}

ml::Text &Header::getLabel() {
    return _label;
}

void Header::setSize(const sf::Vector2f &size) {
    _bg.setSize(size);
    _bg.centerText(_label);
}

void Header::setPosition(const sf::Vector2f &pos) {
    _bg.setPosition(pos);
    _bg.centerText(_label);
}

sf::Vector2f Header::getPosition() const {
    return _bg.getPosition();
}

sf::FloatRect Header::getGlobalBounds() const {
    return _bg.getGlobalBounds();
}

void Header::onThemeApplied(const ml::Theme &theme) {
    if (isThemeLocked()) return;

    _label.setFont(get(Fonts::Bold));

    _bg.setOutlineColor(theme.border);
    _bg.setOutlineThickness(theme.borderThickness);
    _bg.setFillColor(theme.primary);

    _label.setFillColor(theme.onPrimary);
}

void Header::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(_bg, states);
    target.draw(_label, states);
}
