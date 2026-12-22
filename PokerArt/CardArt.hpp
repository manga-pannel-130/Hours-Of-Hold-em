#pragma once
#include <string>

namespace poker_art {
template<class Card>
std::string pngPath(Card& card) {
    return "PokerArt/png/" + card.getShape() + "_" +
           std::to_string(card.getVal()) + ".png";
}
}
