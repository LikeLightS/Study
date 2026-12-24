#include "ofstream12.h"

void ofstream12::reset()
{
    fByteIndex = 0;
    fBitIndex = 7;
}

// Write bit 1 to buffer
void ofstream12::writeBit1()
{
    if (fBitIndex == 7)
    {
        fBuffer[fByteIndex] = std::byte{0}; // Clear byte before writing
    }
    fBuffer[fByteIndex] |= std::byte(1 << fBitIndex);
    completeWriteBit();
}

// Write bit 0 to buffer
void ofstream12::writeBit0()
{
    if (fBitIndex == 7)
    {
        fBuffer[fByteIndex] = std::byte{0}; // Clear byte before writing
    }
    fBuffer[fByteIndex] &= ~std::byte(1 << fBitIndex);
    completeWriteBit();
}

// Housekeeping helper: Updates bit/byte positions and triggers buffer flushes
void ofstream12::completeWriteBit()
{
    fBitIndex--;
    if (fBitIndex < 0)
    {
        fBitIndex = 7;
        fByteIndex++;

        // Buffer full: write to disk and reset
        if (fByteIndex == fBufferSize)
        {
            flush();
        }
    }
}



ofstream12::ofstream12( const char *aFileName, size_t aBufferSize)
: fBufferSize(aBufferSize), fByteIndex(0), fBitIndex(7){
    if (aFileName != nullptr)
    {
        open(aFileName);
    }
}
ofstream12::~ofstream12(){
    close();
    delete fBuffer;
}

void ofstream12::open( const char *aFileName ){
    if (aFileName != nullptr)
    {
        fOStream.open(aFileName, std::ios::binary);
        reset();
    }
}
void ofstream12::close(){
    if (is_open())
    {
        flush();
        fOStream.close();
    }
}

bool ofstream12::good() const{ return fOStream.good(); }
bool ofstream12::is_open() const{ return fOStream.is_open(); }
    
void ofstream12::flush(){
    if (is_open())
    {
        // Calculate total bytes ready to be written
        size_t bytesToWrite = fByteIndex;

        // Include partial byte currently being filled if bits have been written
        if (fBitIndex < 7)
        {
            bytesToWrite += 1;
        }

        if (bytesToWrite > 0)
        {
            fOStream.write(reinterpret_cast<const char*>(fBuffer), bytesToWrite);
            fOStream.flush();
        }

        // Reset buffer indices
        reset();
    }
}

ofstream12& ofstream12::operator<<( size_t aValue ){
    for (int i = 11; i >= 0; --i)
    {
        if ((aValue >> i) & 1) { writeBit1(); }
        else { writeBit0(); }
    }
    return *this;
}