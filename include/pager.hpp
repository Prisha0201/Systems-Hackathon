#ifndef PAGER_HPP
#define PAGER_HPP
#include <string>
#include <cstddef>
#include <array>
#include <cstdint>

constexpr uint32_t PAGE_SIZE = 4096;
constexpr uint32_t ENTITY_SIZE = 291;
constexpr uint32_t ENTITIES_PER_PAGE = PAGE_SIZE / ENTITY_SIZE;
constexpr uint32_t MAX_PAGES = 100;
constexpr uint32_t MAX_ENTITIES = ENTITIES_PER_PAGE*MAX_PAGES;

struct Page 
{
    std::array<uint8_t, PAGE_SIZE> data{};
    bool loaded = false;
    bool dirty = false;
};

class Pager 
{
    public:
        Pager(const std::string& filename);
        ~Pager();
        void* entitySlot(uint32_t index);
        size_t getFileSize() const;
        void close();
    private:
        std::string filename;
        uint32_t pageCount;
        std::array<Page, MAX_PAGES> pages;
        void loadPage(uint32_t pageIndex);
        void flushPage(uint32_t pageIndex);  

};

#endif