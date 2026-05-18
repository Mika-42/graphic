module;
#include <memory>
#include <glm/glm.hpp>
#include <limits>
#include <algorithm>
#include <unordered_set>
#include <glm/gtc/epsilon.hpp>

export module mka.graphic.layout.scroll;
import mka.graphic.view;
import mka.graphic.mouseview;
import mka.graphic.sanitize;
import mka.graphic.log;

inline bool isEq(const glm::vec2 &a, const glm::vec2 &b, float eps = 0.01f) {
    return glm::all(glm::epsilonEqual(a, b, glm::vec2(eps)));
}

export namespace mka::graphic {
    class ScrollLayout : public View::Layout {
    public:
        ScrollLayout(View *parent) : View::Layout(parent) {
        	this->parent = parent;
		}

        ScrollLayout &addChild(std::shared_ptr<View> child) {
            scrollChildren.emplace(child);
            return *this;
        }

        ScrollLayout &removeChild(std::shared_ptr<View> child) {
            scrollChildren.erase(child);
            return *this;
        }

        ScrollLayout &setMinScroll(const glm::vec2& min) {
            minScroll = glm::clamp(min, glm::vec2(0.0f), maxScroll);
            clampScroll();
            return *this;
        }

        ScrollLayout &setMinScrollX(const float min) {
            minScroll.x = sanitizeFloat(min, 0.0f);
            clampScroll();
            return *this;
        }

        ScrollLayout &setMinScrollY(const float min) {
            minScroll.y = sanitizeFloat(min, 0.0f);
            clampScroll();
            return *this;
        }
        
        const glm::vec2& getMinScroll() const { return minScroll; }

        ScrollLayout &setMaxScroll(const glm::vec2& max) {
            maxScroll = glm::max(max, minScroll);
            clampScroll();
            return *this;
        }

        ScrollLayout &setMaxScrollX(const float max) {
            maxScroll.x = sanitizeFloat(max, minScroll.x);
            clampScroll();
            return *this;
        }

        ScrollLayout &setMaxScrollY(const float max) {
            maxScroll.y = sanitizeFloat(max, minScroll.y);
            clampScroll();
            return *this;
        }
        
        const glm::vec2& getMaxScroll() const { return maxScroll; }

        void setScroll(const glm::vec2 &s) {
            glm::vec2 clamped = glm::clamp(s, minScroll, maxScroll);
            if (!isEq(scrollOffset,clamped)) {
                scrollOffset = clamped;
                parent->ScrollChanged.send(scrollOffset);
            }
        }

        void setScrollX(float x) {
            setScroll({x, scrollOffset.y});
        }

        void setScrollY(float y) {
            setScroll({scrollOffset.x, y});
        }

        const glm::vec2 &getScroll() const { return scrollOffset; }

    private:
        std::unordered_set<std::shared_ptr<View>> scrollChildren;
        glm::vec2 minScroll = glm::vec2(std::numeric_limits<float>::lowest());
        glm::vec2 maxScroll = glm::vec2(std::numeric_limits<float>::max());
        glm::vec2 scrollOffset = glm::vec2(0.0f);
        glm::vec2 scrolledOffset = glm::vec2(0.0f);
		View* parent = nullptr;

        void clampScroll() {
            scrollOffset = glm::clamp(scrollOffset, minScroll, maxScroll);
        }

        void apply() override {
            if (!parent) return;
 
            clampScroll();

                if(!isEq(scrolledOffset,scrollOffset)) {
            for (auto& child : scrollChildren) {

					if (!child || !child->isVisible() || child->getParent() != parent) {
						continue;
					}
					// Corriger la position actuelle : annuler l'ancien delta, appliquer le nouveau
					glm::vec2 currentPos = child->getPosition(View::PositionType::Relative);
                
					glm::vec2 newPos = currentPos - scrolledOffset + scrollOffset;
					child->setPosition(newPos);

					child->setLayoutSize(child->getPrefferedSize());
				}
            }
			scrolledOffset = scrollOffset;
        }
    };
} // namespace mka::graphic
