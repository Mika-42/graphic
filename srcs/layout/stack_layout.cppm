module;
#include <memory>
#include <glm/glm.hpp>
export module mka.graphic.layout.stack;
import mka.graphic.view;
import mka.graphic.sanitize;
import mka.graphic.log;

export namespace mka::graphic {
    class StackLayout : public View::Layout {
    public:
        StackLayout(View* parent) : View::Layout(parent) {}

        enum class Direction { Vertical, Horizontal };
        enum class Align { Start, Center, End };

        StackLayout &setDirection(Direction d) {
            direction = d;
            return *this;
        }

        StackLayout &setAlign(Align a) {
            alignment = a;
            return *this;
        }

        StackLayout &setGap(float g) {
            gap = sanitizeFloat(g, 0.0f);
            return *this;
        }

    private:
        Direction direction = Direction::Vertical;
        Align alignment = Align::Start;
        float gap = 0.0f;

        float alignOffset(float childSize, float containerSize) {
            switch (alignment) {
                case Align::Center:
                    return (containerSize - childSize) * 0.5f;
                case Align::End:
                    return containerSize - childSize;
                default:
                    return 0.0f;
            }
        }

        // Calcule la taille des enfants en mode Fill en partageant l'espace restant
        void resolveSizes(std::vector<std::shared_ptr<View>>& views, 
                          float availableSize, 
                          bool isVertical) {
            
            // 1. D'abord, calculer les tailles des widgets Fixed et Auto
            float usedSize = 0.0f;
            std::vector<std::shared_ptr<View>> fillViews;
            
            for (auto& child : views) {
                if (!child || !child->isVisible()) continue;
                
                glm::vec2 available = {availableSize, availableSize};
                glm::vec2 size = child->resolveSize(available);
                
                if (child->getSizeMode() == View::SizeMode::Fill) {
                    // Stocker les widgets Fill pour plus tard
                    fillViews.push_back(child);
                } else {
                    // Pour Fixed et Auto, prendre leur taille normale
                    float childSize = isVertical ? size.y : size.x;
                    usedSize += childSize + gap;
                    
                    child->setLayoutSize(size);
                }
            }
            
            // Retirer le dernier gap
            if (!views.empty() && views.size() > fillViews.size()) {
                usedSize -= gap;
            }
            
            // 2. Distribuer l'espace restant aux widgets Fill
            float remaining = availableSize - usedSize;
            float fillSizePerWidget = fillViews.empty() ? 0.0f : remaining / fillViews.size();
            
            for (auto& child : fillViews) {
                glm::vec2 size;
                if (isVertical) {
                    size = glm::vec2(availableSize, fillSizePerWidget);
                } else {
                    size = glm::vec2(fillSizePerWidget, availableSize);
                }
                
                // Enlever le gap pour le dernier widget Fill si nécessaire
                // (le gap sera ajouté dans applyVertical/Horizontal)
                
                child->setLayoutSize(size);
            }
        }

    public:
        virtual void apply() override {
            const glm::vec2 available = {
                geometry().z,
                geometry().w 
            };
            
            if (direction == Direction::Vertical) {
                applyVertical(available - glm::vec2(0.0f, gap));
            } else {
                applyHorizontal(available - glm::vec2(gap, 0.0f));
            }
        }

    private:
        void applyVertical(const glm::vec2 &available) {
            auto& childrenRef = children();
            
            // Résoudre d'abord toutes les tailles
            resolveSizes(childrenRef, available.y, true);
            
            float offset = 0.0f;
            bool first = true;
            
            for (auto &child : childrenRef) {
                if (!child || !child->isVisible()) continue;
                
                if (!first) {
                    offset += gap;
                }
                first = false;
                
                glm::vec2 childSize = child->getPrefferedSize();
                
                // S'assurer que la largeur est correcte (Fill en largeur)
                if (child->getSizeMode() == View::SizeMode::Fill) {
                    childSize.x = available.x;
                    child->setLayoutSize(childSize);
                } else {
                    // Re-résoudre la largeur (peut être Auto/Fixed)
                    glm::vec2 resolved = child->resolveSize(available);
                    childSize.x = resolved.x;
                    child->setLayoutSize(childSize);
                }
                
                float x = alignOffset(childSize.x, available.x);
                child->setPosition({x, offset});
                
                offset += childSize.y;
            }
        }

        void applyHorizontal(const glm::vec2 &available) {
            auto& childrenRef = children();
            
            // Résoudre d'abord toutes les tailles
            resolveSizes(childrenRef, available.x, false);
            
            float offset = 0.0f;
            bool first = true;
            
            for (auto &child : childrenRef) {
                if (!child || !child->isVisible()) continue;
                
                if (!first) {
                    offset += gap;
                }
                first = false;
                
                glm::vec2 childSize = child->getPrefferedSize();
                
                // S'assurer que la hauteur est correcte (Fill en hauteur)
                if (child->getSizeMode() == View::SizeMode::Fill) {
                    childSize.y = available.y;
                    child->setLayoutSize(childSize);
                } else {
                    // Re-résoudre la hauteur (peut être Auto/Fixed)
                    glm::vec2 resolved = child->resolveSize(available);
                    childSize.y = resolved.y;
                    child->setLayoutSize(childSize);
                }
                
                float y = alignOffset(childSize.y, available.y);
                child->setPosition({offset, y});
                
                offset += childSize.x;
            }
        }
    };
} // namespace mka::graphic
