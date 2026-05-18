module;
#include <memory>
#include <glm/glm.hpp>
#include <ranges>
export module mka.graphic.layout.stack;
import mka.graphic.view;
import mka.graphic.sanitize;
import mka.graphic.log;

//TODO add/remove chld
export namespace mka::graphic {
    class StackLayout : public View::Layout {
    public:
        StackLayout(View *parent) : View::Layout(parent) {}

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

        StackLayout &reverse(bool v) {
            reversed = v;
            return *this;
        }

    private:
        Direction direction = Direction::Vertical;
        Align alignment = Align::Start;
        float gap = 0.0f;
        bool reversed = false;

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

        void resolveSizes(std::vector<std::shared_ptr<View>> &views, float availableSize, bool isVertical) {

            float usedSize = 0.0f;
            std::vector<std::shared_ptr<View>> fillViews;

            for (auto &child : views) {
                if (!child || !child->isVisible())
                    continue;

                glm::vec2 available = {availableSize, availableSize};
                glm::vec2 size = child->resolveSize(available);

                if (child->getSizeMode() == View::SizeMode::Fill) {
                    fillViews.push_back(child);
                } else {
                    float childSize = isVertical ? size.y : size.x;
                    usedSize += childSize + gap;

                    child->setLayoutSize(size);
                }
            }

            if (!views.empty() && views.size() > fillViews.size()) {
                usedSize -= gap;
            }

            float remaining = availableSize - usedSize;
            float fillSizePerWidget = fillViews.empty() ? 0.0f : remaining / fillViews.size();

            for (auto &child : fillViews) {
                glm::vec2 size;
                if (isVertical) {
                    size = glm::vec2(availableSize, fillSizePerWidget);
                } else {
                    size = glm::vec2(fillSizePerWidget, availableSize);
                }

                child->setLayoutSize(size);
            }
        }

    public:
        virtual void apply() override {
            const glm::vec2 available = {geometry().z, geometry().w};

            float streachable = 0.0f;

            for (const auto &child : children()) {
                if (child && child->isVisible() && child->getSizeMode() == View::SizeMode::Fill) {
                    streachable += 1.0f;
                }
            }

            if (direction == Direction::Vertical) {
                applyVertical(available - glm::vec2(0.0f, streachable * gap));
            } else {
                applyHorizontal(available - glm::vec2(streachable * gap, 0.0f));
            }
        }

    private:
        void applyVertical(const glm::vec2 &available) {
            auto &childrenRef = children();

            resolveSizes(childrenRef, available.y, true);

            float offset = 0.0f;
            bool first = true;

            if (reversed) {

                for (auto &child : childrenRef | std::views::reverse) {
                    if (!child || !child->isVisible())
                        continue;

                    if (!first) {
                        offset += gap;
                    }
                    first = false;

                    glm::vec2 childSize = child->getPrefferedSize();

                    if (child->getSizeMode() == View::SizeMode::Fill) {
                        childSize.x = available.x;
                        child->setLayoutSize(childSize);
                    } else {
                        glm::vec2 resolved = child->resolveSize(available);
                        childSize.x = resolved.x;
                        child->setLayoutSize(childSize);
                    }

                    float x = alignOffset(childSize.x, available.x);
                    child->setPosition({x, offset});

                    offset += childSize.y;
                }
            } else {
                for (auto &child : childrenRef) {
                    if (!child || !child->isVisible())
                        continue;

                    if (!first) {
                        offset += gap;
                    }
                    first = false;

                    glm::vec2 childSize = child->getPrefferedSize();

                    if (child->getSizeMode() == View::SizeMode::Fill) {
                        childSize.x = available.x;
                        child->setLayoutSize(childSize);
                    } else {
                        glm::vec2 resolved = child->resolveSize(available);
                        childSize.x = resolved.x;
                        child->setLayoutSize(childSize);
                    }

                    float x = alignOffset(childSize.x, available.x);
                    child->setPosition({x, offset});

                    offset += childSize.y;
                }
            }
        }

        void applyHorizontal(const glm::vec2 &available) {
            auto &childrenRef = children();
            resolveSizes(childrenRef, available.x, false);

            float offset = 0.0f;
            bool first = true;

            if (reversed) {
                for (auto &child : childrenRef | std::views::reverse) {
                    if (!child || !child->isVisible())
                        continue;

                    if (!first) {
                        offset += gap;
                    }
                    first = false;

                    glm::vec2 childSize = child->getPrefferedSize();

                    if (child->getSizeMode() == View::SizeMode::Fill) {
                        childSize.y = available.y;
                        child->setLayoutSize(childSize);
                    } else {
                        glm::vec2 resolved = child->resolveSize(available);
                        childSize.y = resolved.y;
                        child->setLayoutSize(childSize);
                    }

                    float y = alignOffset(childSize.y, available.y);
                    child->setPosition({offset, y});

                    offset += childSize.x;
                }

            } else {
                for (auto &child : childrenRef) {
                    if (!child || !child->isVisible())
                        continue;

                    if (!first) {
                        offset += gap;
                    }
                    first = false;

                    glm::vec2 childSize = child->getPrefferedSize();

                    if (child->getSizeMode() == View::SizeMode::Fill) {
                        childSize.y = available.y;
                        child->setLayoutSize(childSize);
                    } else {
                        glm::vec2 resolved = child->resolveSize(available);
                        childSize.y = resolved.y;
                        child->setLayoutSize(childSize);
                    }

                    float y = alignOffset(childSize.y, available.y);
                    child->setPosition({offset, y});

                    offset += childSize.x;
                }
            }
        }
    };
} // namespace mka::graphic
