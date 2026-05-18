/**
 * @file anchor_layout.cppm
 * @brief AnchorLayout - Système d'ancrage simple et cumulatif
 *
 * ## RÈGLES PRÉCISES
 *
 * ### SizeMode::Fixed
 * - Left+Right → **dernière ancre retenue** (pas de resize)
 * - Aucune ancre → **centré** (x/y = 50%)
 *
 * ### SizeMode::Fill
 * - Left+Right → **stretch** entre marges (resize)
 * - Autres → taille complète + position
 *
 * ## API
 * @code
 * layout->top(child, 20).left(child, 10);  // Cumulatif
 * layout->center(child);                   // Centre vertical
 * layout->middle(child);                   // Centre horizontal
 * @endcode
 */
module;
#include <algorithm>
#include <glm/glm.hpp>
#include <memory>
#include <unordered_map>
#include <vector>

export module mka.graphic.layout.anchor;
import mka.graphic.view;
import mka.graphic.sanitize;
import mka.graphic.log;

export namespace mka::graphic {

    /**
     * @brief Points d'ancrage (cumulatifs)
     */
    enum class Anchor {
        None = 0u,
        Left = 1u << 0,
        Right = 1u << 1,
        Top = 1u << 2,
        Bottom = 1u << 3,
        /** Centre VERTICAL (axe Y) */
        Center = 1u << 4,
        /** Centre HORIZONTAL (axe X) */
        Middle = 1u << 5
    };
    inline Anchor operator|(Anchor a, Anchor b) {
        return static_cast<Anchor>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
    }

    inline Anchor operator&(Anchor a, Anchor b) {
        return static_cast<Anchor>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
    }

    class AnchorLayout : public View::Layout {
    public:
        struct AnchorRule {
            Anchor anchor = Anchor::None;
            float margin = 0.0f;
            float offsetX = 0.0f;
            float offsetY = 0.0f;
            Anchor lastHorizontal = Anchor::None;
            Anchor lastVertical = Anchor::None;
        };

        explicit AnchorLayout(View *parent) : View::Layout(parent) {}

        /**
         * @brief Ancre un enfant (cumulatif)
         * @param child Enfant
         * @param anchor Ancre (Left, Top, Center, Middle...)
         * @param margin Marge (cumulée)
         * @param offset Décalage pixel (cumulé)
         */
        AnchorLayout &anchorChild(std::shared_ptr<View> child, Anchor anchor, float margin = 0.0f,
                                  float offset = 0.0f) {

            auto &rule = rules_[child.get()];
            const uint8_t newBit = static_cast<uint8_t>(anchor);
            const uint8_t currentBits = static_cast<uint8_t>(rule.anchor);

            rule.anchor = static_cast<Anchor>(currentBits | newBit);
            rule.margin += sanitizeFloat(margin);

            if (newBit & static_cast<uint8_t>(Anchor::Left | Anchor::Right | Anchor::Middle)) {
                rule.lastHorizontal = anchor;
                rule.offsetX += sanitizeFloat(offset);
            }
            if (newBit & static_cast<uint8_t>(Anchor::Top | Anchor::Bottom | Anchor::Center)) {
                rule.lastVertical = anchor;
                rule.offsetY += sanitizeFloat(offset);
            }

            return *this;
        }

AnchorLayout &removeChild(std::shared_ptr<View> child) {
	rules_.erase(child.get());
	return *this;
}
        AnchorLayout &left(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Left, margin, offset);
        }
        AnchorLayout &right(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Right, margin, offset);
        }
        AnchorLayout &top(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Top, margin, offset);
        }
        AnchorLayout &bottom(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Bottom, margin, offset);
        }
        AnchorLayout &center(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Center, margin, offset);
        }
        AnchorLayout &middle(std::shared_ptr<View> child, float margin = 0, float offset = 0) {
            return anchorChild(child, Anchor::Middle, margin, offset);
        }

    private:
        std::unordered_map<View *, AnchorRule> rules_;

        bool hasLeftRight(Anchor a) const {
            return (a & (Anchor::Left | Anchor::Right)) == (Anchor::Left | Anchor::Right);
        }

        bool hasTopBottom(Anchor a) const {
            return (a & (Anchor::Top | Anchor::Bottom)) == (Anchor::Top | Anchor::Bottom);
        }

        bool hasHorizontalAnchor(Anchor a) const {
            return static_cast<bool>(a & (Anchor::Left | Anchor::Right | Anchor::Middle));
        }

        bool hasVerticalAnchor(Anchor a) const {
            return static_cast<bool>(a & (Anchor::Top | Anchor::Bottom | Anchor::Center));
        }

float computeHorizontalPos(const AnchorRule& rule, float parentWidth, float childWidth, 
                         View::SizeMode childMode) const {
    if (childMode == View::SizeMode::Fill && hasLeftRight(rule.anchor)) {
        return rule.margin + rule.offsetX;
    }
    
    if (rule.lastHorizontal == Anchor::Left) {
        return rule.margin + rule.offsetX;
    } else if (rule.lastHorizontal == Anchor::Right) {
        return parentWidth - childWidth - rule.margin + rule.offsetX;
    } else if (rule.lastHorizontal == Anchor::Middle) {
        return (parentWidth - childWidth) * 0.5f + rule.offsetX;
    }
    
    return (parentWidth - childWidth) * 0.5f;
}

float computeVerticalPos(const AnchorRule& rule, float parentHeight, float childHeight, 
                       View::SizeMode childMode) const {
    if (childMode == View::SizeMode::Fill && hasTopBottom(rule.anchor)) {
        return rule.margin + rule.offsetY;
    }
    
    if (rule.lastVertical == Anchor::Top) {
        return rule.margin + rule.offsetY;
    } else if (rule.lastVertical == Anchor::Bottom) {
        return parentHeight - childHeight - rule.margin + rule.offsetY;
    } else if (rule.lastVertical == Anchor::Center) {
        return (parentHeight - childHeight) * 0.5f + rule.offsetY;
    }
    
    return (parentHeight - childHeight) * 0.5f;
}

        void apply() override {
            if (children().empty()) {
                return;
			}

            const auto parentGeom = geometry();
            const glm::vec2 parentSize{parentGeom.z, parentGeom.w};

            for (auto &child : children()) {
                if (!child || !child->isVisible() || child->getParent() != parent()) {
                    continue;
				}

                auto it = rules_.find(child.get());
                const AnchorRule *rule = (it != rules_.end()) ? &it->second : nullptr;

				View::SizeMode mode = child->getSizeMode();
                glm::vec2 size = child->resolveSize(parentSize);
                
				child->setSizeMode(View::SizeMode::Fixed);
				size = child->resolveSize(parentSize);
				child->setSizeMode(mode);

                if (mode == View::SizeMode::Fill) {
                    if (hasLeftRight(rule->anchor)) {
                        size.x = parentSize.x - rule->margin * 2.0f;
                    }
                    if (hasTopBottom(rule->anchor)) {
                        size.y = parentSize.y - rule->margin * 2.0f;
                    }
                }

                glm::vec2 pos;
                if (!rule || !hasHorizontalAnchor(rule->anchor)) {
                    pos.x = (parentSize.x - size.x) * 0.5f; // AUTO-CENTRE X
                } else {
                    pos.x = computeHorizontalPos(*rule, parentSize.x, size.x, mode);
                }
                if (!rule || !hasVerticalAnchor(rule->anchor)) {
                    pos.y = (parentSize.y - size.y) * 0.5f; // AUTO-CENTRE Y
                } else {
                    pos.y = computeVerticalPos(*rule, parentSize.y, size.y, mode);
                }

                child->setLayoutSize(size);
                child->setPosition(pos);
            }
        }
    };
} // namespace mka::graphic
