module;
#include <algorithm>
#include <cstddef>
#include <glm/glm.hpp>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

export module mka.graphic.layout.grid;
import mka.graphic.view;
import mka.graphic.sanitize;
import mka.graphic.log;

export namespace mka::graphic {

    class GridLayout : public View::Layout {
    public:
        enum class Unit : uint8_t { Px, Fr };
        enum class Align { Start, Center, End };

        struct Size {
            Unit unit;
            float value;
        };
        static inline const auto px = [](float v) -> Size { return {Unit::Px, sanitizeFloat(v, 0.0f)}; };
        static inline const auto fr = [](float v) -> Size { return {Unit::Fr, sanitizeFloat(v, 0.001f)}; };

    private:
        struct GridCell {
            size_t row, col, rowSpan = 1, colSpan = 1;
            Align hAlign = Align::Start, vAlign = Align::Start;
        };

        struct TrackCache {
            std::vector<float> positions, sizes;
            float totalSize = 0.0f;
        };

        mutable TrackCache colCache, rowCache;
        std::unordered_map<View *, GridCell> childCells;
        std::vector<Size> columns, rows;
        glm::vec2 gaps = {0.0f, 0.0f};

    public:
        GridLayout(View *parent) : View::Layout(parent) {}

        GridLayout &setColumns(const std::vector<Size> &c) {
            columns = c;
            return *this;
        }
        GridLayout &setRows(const std::vector<Size> &r) {
            rows = r;
            return *this;
        }

        GridLayout &placeChild(std::shared_ptr<View> child, size_t row, size_t col, size_t rowSpan = 1, size_t colSpan = 1,
                        Align h = Align::Start, Align v = Align::Start) {
            childCells[child.get()] = {row, col, rowSpan, colSpan, h, v};
			return *this;
        }

		GridLayout& removeChild(std::shared_ptr<View> child) {
			childCells.erase(child.get());
			return *this;
		}

        GridLayout &setGap(float v) {
            gaps = glm::vec2(sanitizeFloat(v));
            return *this;
        }

        GridLayout &setRowGap(float v) {
            gaps.x = sanitizeFloat(v);
            return *this;
        }

        GridLayout &setColumnGap(float v) {
            gaps.y = sanitizeFloat(v);
            return *this;
        }

        virtual void apply() override {
            if (columns.empty() || rows.empty() || children().empty())
                return;

            const auto geom = geometry();
            colCache = computeTracks(columns, geom.z, gaps.y);
            rowCache = computeTracks(rows, geom.w, gaps.x);

            resolveChildSizes();
            positionChildren();
        }

    private:
        TrackCache computeTracks(const std::vector<Size> &tracks, float containerSize, float gap) const {
            TrackCache cache;
            if (tracks.empty())
                return cache;

            const size_t n = tracks.size();
            float fixed = 0.0f, flexTotal = 0.0f;

            for (const auto &t : tracks) {
                (t.unit == Unit::Px ? fixed : flexTotal) += t.value;
            }

            const float gapsTotal = gap * std::max(0, static_cast<int>(n) - 1);
            const float flexSpace = std::max(0.0f, containerSize - fixed - gapsTotal);
            const float frSize = flexTotal > 0 ? flexSpace / flexTotal : 0.0f;

            cache.positions.resize(n);
            cache.sizes.resize(n);

            float x = 0.0f;
            for (size_t i = 0; i < n; ++i) {
                cache.sizes[i] = (tracks[i].unit == Unit::Px) ? tracks[i].value : frSize * tracks[i].value;
                cache.positions[i] = x;
                x += cache.sizes[i] + (i < n - 1 ? gap : 0.0f);
            }

            cache.totalSize = x;
            return cache;
        }

        float cellSize(const TrackCache &cache, size_t start, size_t span, float gap) const {
            float s = 0.0f;
            for (size_t i = 0; i < span; ++i) {
                size_t idx = start + i;
                if (idx < cache.sizes.size()) {
                    s += cache.sizes[idx];
                    if (i > 0)
                        s += gap;
                }
            }
            return s;
        }

        float alignOffset(Align a, float child, float cell) {
            switch (a) {
                case Align::Center:
                    return (cell - child) * 0.5f;
                case Align::End:
                    return cell - child;
                default:
                    return 0.0f;
            }
        }

        void resolveChildSizes() {
            for (auto &child : children()) {
                if (!child || !child->isVisible())
                    continue;
                auto it = childCells.find(child.get());
                if (it == childCells.end())
                    continue;

                const auto &c = it->second;
                const float cw = cellSize(colCache, c.col, c.colSpan, gaps.y);
                const float ch = cellSize(rowCache, c.row, c.rowSpan, gaps.x);
                child->setLayoutSize(child->resolveSize({cw, ch}));
            }
        }

        void positionChildren() {
            for (auto &child : children()) {
                if (!child || !child->isVisible() || child->getParent() != parent())
                    continue;
                auto it = childCells.find(child.get());
                if (it == childCells.end())
                    continue;

                const auto &c = it->second;
                const glm::vec2 sz = child->getPrefferedSize();

                size_t sc = std::min(c.col, colCache.positions.size() - 1);
                size_t sr = std::min(c.row, rowCache.positions.size() - 1);

                float cx = colCache.positions[sc];
                float cy = rowCache.positions[sr];
                float cw = cellSize(colCache, c.col, c.colSpan, gaps.y);
                float ch = cellSize(rowCache, c.row, c.rowSpan, gaps.x);

                child->setPosition({cx + alignOffset(c.hAlign, sz.x, cw), cy + alignOffset(c.vAlign, sz.y, ch)});
            }
        }
    };
} // namespace mka::graphic
