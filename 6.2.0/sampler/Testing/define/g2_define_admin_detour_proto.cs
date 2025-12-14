using System.Runtime.InteropServices;

namespace GDK
{
#if _WIN64
    using G2WPARAM = System.UInt64;
    using G2LPARAM = System.Int64;
    using G2UPARAM = System.IntPtr;
    using G2RESULT = System.Int64;
#else
    using G2WPARAM = System.UInt32;
    using G2LPARAM = System.Int32;
    using G2UPARAM = System.IntPtr;
    using G2RESULT = System.Int32;
#endif

    public struct G2ADMIN_DETOUR_PROTO_CALLBACK
    {
        public enum TYPE
        {
            on_connected = 0,
            on_disconnected = 1,
            on_receive_alive_check = 2,
            on_receive_rest_api = 3,

            CALLBACK_COUNT = 4
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT
    {
        public uint reason;
        public int reason_user;
    }
}
