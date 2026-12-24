#pragma once

// Prepares the console for the animation and restores it on destruction.
class Terminal
{
public:
    Terminal();
    ~Terminal();
    Terminal(const Terminal &) = delete;
    Terminal &operator=(const Terminal &) = delete;

    void size(int &rows, int &cols) const;

#ifdef _WIN32
private:
    unsigned codePage;
#endif
};
