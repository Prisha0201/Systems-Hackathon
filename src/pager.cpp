#include "pager.hpp"
#include <fstream>
#include <stdexcept>
#include <string>

Pager::Pager(const std::string& filename):filename(filename),pageCount(0)
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (file.is_open())
    {
        size_t fileSize = file.tellg();
        if (fileSize % PAGE_SIZE != 0)
        {
            throw std::runtime_error("Corrupted file: size is not a multiple of PAGE_SIZE.");
        }
        pageCount = fileSize / PAGE_SIZE;
        file.close();
    }
    else
    {
        
        std::ofstream newFile(filename, std::ios::binary);
        if (!newFile.is_open())
        {
            throw std::runtime_error("Failed to create file: " + filename);
        }
        newFile.close();
    }

}

Pager::~Pager()
{
    close();
}

void* Pager::entitySlot(uint32_t index)
{
    if (index >= MAX_ENTITIES)
    {
        throw std::out_of_range("Entity index out of range");
    }

    uint32_t pageIndex = index / ENTITIES_PER_PAGE;
    uint32_t offset = (index % ENTITIES_PER_PAGE) * ENTITY_SIZE;

    if (!pages[pageIndex].loaded)
    {
        loadPage(pageIndex);
    }

    return pages[pageIndex].data.data() + offset;
}

void Pager::loadPage(uint32_t pageIndex)
{
    if (pageIndex >= MAX_PAGES)
    {
        throw std::out_of_range("Page index out of range");
    }

    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open file");
    }

    file.seekg(pageIndex * PAGE_SIZE);
    if (file.read(reinterpret_cast<char*>(pages[pageIndex].data.data()), PAGE_SIZE))
    {
        pages[pageIndex].loaded = true;
    }
    else
    {
        // If the page does not exist in the file, initialize it with zeros
        pages[pageIndex].data.fill(0);
        pages[pageIndex].loaded = true;
    }

    file.close();
}

void Pager::flushPage(uint32_t pageIndex)
{
        if (!pages[pageIndex].dirty)
        {
            return;
        }
        std::ofstream file(filename, std::ios::binary | std::ios::in | std::ios::out);
        if (!file.is_open())
        {
            throw std::runtime_error("Failed to open file");
        }
        file.seekp(pageIndex*PAGE_SIZE);
        file.write(reinterpret_cast<const char*>(pages[pageIndex].data.data()), PAGE_SIZE);
        pages[pageIndex].dirty = false;
        file.close();
    
}
size_t Pager::getFileSize() const
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open file");
    }
    return file.tellg();
}

void Pager::close()
{
    for(uint32_t i = 0;i<MAX_PAGES;++i)
    {
        if(pages[i].loaded)
        {
            flushPage(i);
        }
    }
}