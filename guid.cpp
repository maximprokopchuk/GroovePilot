#include <dxgi.h>
namespace juce {template<class T> class ComSmartPtr;}
template<> const GUID& __mingw_uuidof<juce::ComSmartPtr<IDXGIDevice>>() {return __uuidof(IDXGIDevice);}
template<> const GUID& __mingw_uuidof<juce::ComSmartPtr<IDXGISurface>>() {return __uuidof(IDXGISurface);}
