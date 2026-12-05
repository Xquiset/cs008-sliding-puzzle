//
// Created by sk8er on 10/13/2026.
//

#include "Card.h"

Card::Card() {
    // _bg is drawn directly, never added as a child, so scene-level disabling
    // never cascades to it. Left enabled it still takes clicks (and focus) from
    // any widget it sits behind, including cards in inactive scenes.
    _bg.setEnabled(false);
    setEnabled(false);

    Card::onThemeApplied(ml::ThemeManager::get());
}

ml::Rectangle &Card::getBackground() {
    return _bg;
}

sf::Vector2f Card::getPosition() const {
    return _bg.getPosition();
}

sf::FloatRect Card::getGlobalBounds() const {
    return _bg.getGlobalBounds();
}

void Card::setSize(const sf::Vector2f &size) {
    _bg.setSize(size);
}

void Card::setPosition(const sf::Vector2f &position) {
    _bg.setPosition(position);
}

void Card::onThemeApplied(const ml::Theme &theme) {
    if (isThemeLocked()) return;

    _bg.setOutlineThickness(theme.borderThickness);
    _bg.setOutlineColor(theme.border);
    _bg.setRadius(theme.radius);
}

void Card::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(_bg, states);
}
