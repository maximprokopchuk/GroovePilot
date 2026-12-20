#ifdef __MINGW32__
struct ISelectionProvider2: ISelectionProvider {
virtual HRESULT STDMETHODCALLTYPE get_FirstSelectedItem(IRawElementProviderSimple**)=0;
virtual HRESULT STDMETHODCALLTYPE get_LastSelectedItem(IRawElementProviderSimple**)=0;
virtual HRESULT STDMETHODCALLTYPE get_CurrentSelectedItem(IRawElementProviderSimple**)=0;
virtual HRESULT STDMETHODCALLTYPE get_ItemCount(int*)=0;
};
__CRT_UUID_DECL(ISelectionProvider2, 0x14f68475, 0xee1c, 0x44f6, 0xa8,0x69, 0xd2,0x39,0x38,0x1f,0x0f,0xe7)
enum {UIA_IsReadOnlyAttributeId=40015, UIA_CaretPositionAttributeId=40038, CaretPosition_Unknown=0,CaretPosition_EndOfLine=1,CaretPosition_BeginningOfLine=2};
#endif
