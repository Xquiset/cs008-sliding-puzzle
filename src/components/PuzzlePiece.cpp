//
// Created by sk8er on 12/3/2026.
//

#include "PuzzlePiece.h"

PuzzlePiece::PuzzlePiece() : _value(0) {
    _label.setFont(get(Fonts::Bold));
    _label.setCharacterSize(ml::ThemeManager::get().fontSizeLarge);

    setEnabled(false);
    _bg.setEnabled(false);
    _bg.setSize({150.f, 150.f});

    _bg.centerText(_label);

    PuzzlePiece::onThemeApplied(ml::ThemeManager::get());
}

PuzzlePiece::PuzzlePiece(const unsigned int value) : PuzzlePiece() {
    _value = value;
    _label.setString(std::to_string(_value));

    _bg.centerText(_label);
}

ml::RectangleWith<AppManifest> &PuzzlePiece::getBackground() {
    return _bg;
}

sf::Vector2f PuzzlePiece::getPosition() const {
    return _bg.getPosition();
}

sf::FloatRect PuzzlePiece::getGlobalBounds() const {
    return _bg.getGlobalBounds();
}

unsigned int PuzzlePiece::getValue() const {
    return _value;
}

void PuzzlePiece::setSize(const sf::Vector2f &size) {
    _bg.setSize(size);
    _bg.centerText(_label);
}

void PuzzlePiece::setPosition(const sf::Vector2f &position) {
    _bg.setPosition(position);
    _bg.centerText(_label);
}

void PuzzlePiece::setValue(const unsigned int value) {
    _value = value;
    _label.setString(std::to_string(_value));
    _bg.centerText(_label);
}

void PuzzlePiece::onThemeApplied(const ml::Theme &theme) {
    if (isThemeLocked()) return;

    _bg.setOutlineThickness(theme.borderThickness);
    _bg.setOutlineColor(theme.border);
    _bg.setRadius(theme.radius);

    _bg.setFillColor(theme.muted);

    _label.setCharacterSize(ml::ThemeManager::get().fontSizeLarge);
    _label.setFillColor(theme.onSurface);
}

void PuzzlePiece::draw(sf::RenderTarget &target, const sf::RenderStates states) const {
    target.draw(_bg, states);
    target.draw(_label, states);
}
