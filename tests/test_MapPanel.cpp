#include "graphics/map/MapPanel.h"
#include "graphics/map/MapTileSettings.h"
#include <doctest/doctest.h>

class TestMapPanel : public MapPanel
{
  public:
    TestMapPanel(lv_obj_t *p, ITileService *s = nullptr) : MapPanel(p, s) {}
    void setHome(GeoPoint &p) { home = p; }
    void setCurrent(GeoPoint &p) { current = p; }
    void setScrolled(GeoPoint &p) { scrolled = p; }
    void redraw(void) { MapPanel::redraw(); }
    void center(void) { MapPanel::center(); }
    void setWidthPixel(int16_t width) { widthPixel = width; }
    void setHeightPixel(int16_t height) { heightPixel = height; }
    void setXStart(uint32_t x) { xStart = x; }
    void setYStart(uint32_t y) { yStart = y; }
    void setTilesX(uint32_t x) { tilesX = x; }
    void setTilesY(uint32_t y) { tilesY = y; }
    void setXOffset(int16_t x) { xOffset = x; }
    void setYOffset(int16_t y) { yOffset = y; }
    uint32_t getXStart() const { return xStart; }
    uint32_t getYStart() const { return yStart; }
    uint8_t getTilesX() const { return tilesX; }
    uint8_t getTilesY() const { return tilesY; }
    int16_t getXOffset() const { return xOffset; }
    int16_t getYOffset() const { return yOffset; }
    GeoPoint getHome() const { return home; }
    GeoPoint getCurrent() const { return current; }
    GeoPoint getScrolled() const { return scrolled; }
    bool isLocked() const { return locked; }

    void redrawAll(void)
    {
        for (int i = 0; i <= tilesX; i++) {
            MapPanel::redraw();
        }
    }
};

TEST_CASE("MapPanel::scroll")
{
    TestMapPanel mapPanel(nullptr, nullptr);

    mapPanel.redrawAll();
    mapPanel.printTiles();

    SUBCASE("Scroll left by one pixel")
    {
        for (int i = 0; i < 256; i++) {
            CHECK(mapPanel.scroll(-1, 0, 256));
            mapPanel.printTiles();
        }
    }

    SUBCASE("Scroll right by one pixel")
    {
        for (int i = 0; i < 256; i++) {
            CHECK(mapPanel.scroll(1, 0, 256));
            mapPanel.printTiles();
        }
    }

    SUBCASE("Scroll up by one pixel")
    {
        for (int i = 0; i < 256; i++) {
            CHECK(mapPanel.scroll(0, -1, 256));
            mapPanel.printTiles();
        }
    }

    SUBCASE("Scroll down by one pixel")
    {
        for (int i = 0; i < 256; i++) {
            CHECK(mapPanel.scroll(0, 1, 256));
            mapPanel.printTiles();
        }
    }
}

TEST_CASE("MapPanel::firstFixRecenter")
{
    const uint8_t oldZoom = MapTileSettings::getZoomLevel();
    const uint8_t oldDefault = MapTileSettings::getDefaultZoom();

    TestMapPanel mapPanel(nullptr, nullptr);
    MapTileSettings::setZoomLevel(3);
    mapPanel.setZoom(3);
    mapPanel.setHomeLocation(22.577230f, 113.922470f);
    mapPanel.setZoom(13);
    mapPanel.setGpsPosition(22.577230f, 113.922470f);

    CHECK(mapPanel.getHome().latitude == doctest::Approx(22.577230f));
    CHECK(mapPanel.getHome().longitude == doctest::Approx(113.922470f));
    CHECK(mapPanel.getHome().zoomLevel == 13);
    CHECK(mapPanel.getCurrent().latitude == doctest::Approx(22.577230f));
    CHECK(mapPanel.getCurrent().longitude == doctest::Approx(113.922470f));
    CHECK(mapPanel.getScrolled().latitude == doctest::Approx(22.577230f));
    CHECK(mapPanel.getScrolled().longitude == doctest::Approx(113.922470f));
    CHECK(MapTileSettings::getZoomLevel() == 13);

    MapTileSettings::setZoomLevel(oldZoom);
    MapTileSettings::setDefaultZoom(oldDefault);
}

TEST_CASE("MapPanel::setGpsPosition without lock does not move view")
{
    const uint8_t oldZoom = MapTileSettings::getZoomLevel();
    const uint8_t oldDefault = MapTileSettings::getDefaultZoom();

    TestMapPanel mapPanel(nullptr, nullptr);
    MapTileSettings::setZoomLevel(3);
    mapPanel.setZoom(3);
    const GeoPoint before = mapPanel.getScrolled();

    mapPanel.setGpsPosition(22.577230f, 113.922470f);
    CHECK(mapPanel.getScrolled().latitude == doctest::Approx(before.latitude));
    CHECK(mapPanel.getScrolled().longitude == doctest::Approx(before.longitude));
    CHECK(!mapPanel.isLocked());

    mapPanel.setLocked(true);
    CHECK(mapPanel.isLocked());
    CHECK(mapPanel.getScrolled().latitude == doctest::Approx(mapPanel.getCurrent().latitude));
    CHECK(mapPanel.getScrolled().longitude == doctest::Approx(mapPanel.getCurrent().longitude));

    MapTileSettings::setZoomLevel(oldZoom);
    MapTileSettings::setDefaultZoom(oldDefault);
}
