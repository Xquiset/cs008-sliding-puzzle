//
// Created by Sam Leighton on 10/12/26.
//

#ifndef INC_AUTO_SUGGEST_MATERIAL_LIGHT_THEME_H
#define INC_AUTO_SUGGEST_MATERIAL_LIGHT_THEME_H

#include <Malena/Malena.h>

struct LightTheme : ml::Theme {
    LightTheme() {
        // Color roles
        primary = sf::Color(59, 96, 143);
        secondary = sf::Color(84, 95, 113);
        surface = sf::Color(217, 218, 224);
        background = sf::Color(248, 249, 255);
        onSurface = sf::Color(25, 28, 32);
        onPrimary = sf::Color(255, 255, 255);
        onBackground = sf::Color(25, 28, 32);
        muted = sf::Color(164, 201, 254);
        border = sf::Color(195, 198, 207);
        borderFocus = sf::Color(115, 119, 127);
        error = sf::Color(186, 26, 26);
        disabled = sf::Color(164, 201, 254);
        onDisabled = sf::Color(0, 28, 57);

        // Fonts
        fontSize = 15.f;
        fontSizeLarge = 20.f;
        fontSizeSmall = 12.f;

        // Geometry
        radius = 4.f;
        spacing = 6.f;
        borderThickness = 1.f;
    }
};

#endif //INC_AUTO_SUGGEST_MATERIAL_LIGHT_THEME_H
