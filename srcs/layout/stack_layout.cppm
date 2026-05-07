module;
#include <memory>
#include <glm/glm.hpp>
export module mka.graphic.layout.stack;
import mka.graphic.view;
import mka.graphic.sanitize;

export namespace mka::graphic {
    class StackLayout : public View::Layout {
    public:
        StackLayout(View* parent) : View::Layout(parent) {}

        enum class Direction { Vertical, Horizontal };
        enum class Align { Start, Center, End, Stretch };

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
        Align alignment = Align::Stretch;
        float gap = 0.0f;

        float alignOffset(float childSize, float containerSize) {
            switch (alignment) {
                case Align::Center:
                    return (containerSize - childSize) * 0.5f;
                case Align::End:
                    return containerSize - childSize;
                default:
                    return 0.0f; // Start/Stretch
            }
        }

    public:
        virtual void apply() override {
            const glm::vec2 available = {
				geometry().z,
				geometry().w 
			};

            if (direction == Direction::Vertical) {
                applyVertical(available);
            } else {
                applyHorizontal(available);
            }
        }

    private:
        void applyVertical(const glm::vec2 &available) {
            float offset = 0.0f;

            for (auto &child : children()) {
                if (!child || !child->isVisible()) {
                    continue;
				}

                glm::vec2 childSize = child->resolveSize({available.x, FLT_MAX});

                float x = alignOffset(childSize.x, available.x);

                child->setPosition({x, offset});

                child->setLayoutSize(childSize);

                offset += childSize.y + gap;
            }
        }

        void applyHorizontal(const glm::vec2 &available) {
            float offset = 0.0f;

            for (auto &child : children()) {
                if (!child || !child->isVisible())
                    continue;

                glm::vec2 childSize = child->resolveSize({FLT_MAX, available.y});

                float y = alignOffset(childSize.y, available.y);

                child->setPosition({offset, y});
                child->setLayoutSize(childSize);

                offset += childSize.x + gap;
            }
        }
    };
} // namespace mka::graphic
