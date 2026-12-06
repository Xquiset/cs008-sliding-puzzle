//
// Created by sk8er on 12/3/2026.
//

#ifndef SLIDING_PUZZLE_PUZZLEPIECE_H
#define SLIDING_PUZZLE_PUZZLEPIECE_H

#include <Malena/Graphics/Primitives/Rectangle.h>
#include <Malena/Traits/Theme/Themeable.h>
#include "../AppManifest.h"

class PuzzlePiece : public ml::ComponentWith<AppManifest>, public ml::Themeable {
    ml::RectangleWith<AppManifest> _bg;
    ml::Text _label;
    unsigned int _value;

public:
    PuzzlePiece();

    explicit PuzzlePiece(unsigned int value);

    // ---- Getters ----
    ml::RectangleWith<AppManifest> &getBackground();

    sf::Vector2f getPosition() const override;

    sf::FloatRect getGlobalBounds() const override;

    unsigned int getValue() const;

    // ---- Setters ----
    void setPosition(const sf::Vector2f &position) override;

    void setSize(const sf::Vector2f &size);

    void setValue(unsigned int value);

    // ---- Getters ----


    // Malena required overrides
    void onThemeApplied(const ml::Theme &theme) override;

    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};


#endif //SLIDING_PUZZLE_PUZZLEPIECE_H
