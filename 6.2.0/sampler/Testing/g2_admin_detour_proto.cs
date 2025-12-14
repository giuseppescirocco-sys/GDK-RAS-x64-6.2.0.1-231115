using System;
using System.Runtime.InteropServices;

namespace GDK
{
    using G2HADMIN_DP = System.Int32;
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

    public interface g2admin_detour_proto_listener
    {
        /// <summary>
        /// @ on_g2admin_detour_ptoro_connected
        /// <para>callback when connected to the administration service</para>
        /// </summary>
        /// <param name="handle">g2_admin_detour_proto control handle</param>
        /// <param name="channel">connection channel value</param>
        void on_g2admin_detour_proto_connected(G2HADMIN_DP handle, int channel);
        /// <summary>
        /// @ on_g2admin_detour_proto_disconnected
        /// <para>callback when disconnected to the administration service</para>
        /// </summary>
        /// <param name="handle">g2_admin_detour_proto control handle</param>
        /// <param name="channel">connection channel value </param>
        /// <param name="reason">reason for disconnection</param>
        /// <param name="reason_user">reason for login failed</param>
        void on_g2admin_detour_proto_disconnected(G2HADMIN_DP handle, int channel, G2DISCONNECT_REASON.TYPE reason, G2SERVICE_LOGIN_FAIL_REASON.TYPE reason_user);
        /// <summary>
        /// @ on_g2admin_detour_proto_receive_response_alive_check
        /// </summary>
        /// <param name="handle">g2_admin_detour_proto control handle</param>
        /// <param name="channel">connection channel value</param>
        /// <param name="check">alive check</param>
        void on_g2admin_detour_proto_receive_response_alive_check(G2HADMIN_DP handle, int channel, int check);
        /// <summary>
        /// @ on_g2admin_detour_proto_receive_rest_api
        /// </summary>
        /// <param name="handle">g2_admin_detour_proto control handle</param>
        /// <param name="channel">connection channel value</param>
        /// <param name="resp">response for rest api</param>
        void on_g2admin_detour_proto_receive_rest_api(G2HADMIN_DP handle, int channel, ref G2REST_API_RESPONSE resp);

    }

    public class g2admin_detour_proto
    {
        #region GDK DLL Import
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern void g2_admin_detour_proto_register_callback(G2HADMIN_DP handle, uint type, G2FUN_LISTENER func);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern G2HADMIN_DP g2_admin_detour_proto_initialize(G2UPARAM param);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern void g2_admin_detour_proto_finalize(G2HADMIN_DP handle);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_options_dispatcher_iocp_use(G2HADMIN_DP handle, [MarshalAs(UnmanagedType.U1)] bool use, int threads);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_options_session_timeout(G2HADMIN_DP handle, uint timeout);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern void g2_admin_detour_proto_startup(G2HADMIN_DP handle);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern void g2_admin_detour_proto_cleanup(G2HADMIN_DP handle);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern int g2_admin_detour_proto_connect(G2HADMIN_DP handle, ref G2NETWORK_INFO ni, ref G2CONNECT_OPTIONS options, out G2CONNECT_RES res);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        protected static extern int g2_admin_detour_proto_connect_on_active_directory(G2HADMIN_DP handle, ref G2NETWORK_INFO ni, ref G2CONNECT_OPTIONS options, out G2CONNECT_RES res);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_disconnect(G2HADMIN_DP handle, int channel, [MarshalAs(UnmanagedType.U1)] bool graceful);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_is_connecting(G2HADMIN_DP handle, int channel);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_is_connected(G2HADMIN_DP handle, int channel);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_is_disconnecting(G2HADMIN_DP handle, int channel);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_is_disconnected(G2HADMIN_DP handle, int channel);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_is_disconnectable(G2HADMIN_DP handle, int channel);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_request_alive_check(G2HADMIN_DP handle, int channel, int check);
        [DllImport(G2PLATFORM.DLL_name, CallingConvention = CallingConvention.StdCall)]
        [return: MarshalAs(UnmanagedType.U1)]
        protected static extern bool g2_admin_detour_proto_request_rest_api(G2HADMIN_DP handle, int channel, ref G2REST_API_REQUEST_V1 req);
        #endregion

        private g2admin_detour_proto()
        {
            this._handle = 0;
            this._param = new G2UPARAM(0);
            this._listener = null;
            this._p2_on_connected = new G2FUN_LISTENER(on_connected);
            this._p2_on_disconnected = new G2FUN_LISTENER(on_disconnected);
            this._p2_on_receive_alive_check = new G2FUN_LISTENER(on_receive_alive_check);
            this._p2_on_receive_rest_api = new G2FUN_LISTENER(on_receive_rest_api);
        }
        ~g2admin_detour_proto()
        {
            cleanup();
        }

        public static g2admin_detour_proto get()
        {
            return s_singleton;
        }

        public static g2admin_detour_proto s_singleton = new g2admin_detour_proto();
        private G2HADMIN_DP _handle;
        private G2UPARAM _param;
        private g2admin_detour_proto_listener _listener;

        #region GDK Callback Delegate
        private void register_callback(G2ADMIN_DETOUR_PROTO_CALLBACK.TYPE id, G2FUN_LISTENER fn) { g2_admin_detour_proto_register_callback(_handle, (uint)id, fn); }
        private G2FUN_LISTENER _p2_on_connected;
        private G2FUN_LISTENER _p2_on_disconnected;
        private G2FUN_LISTENER _p2_on_receive_alive_check;
        private G2FUN_LISTENER _p2_on_receive_rest_api;
        #endregion

        public G2HADMIN_DP safe_handle() { return _handle; }

        /// <summary>
        /// @ startup
        /// <para>This method creates g2admin_detour_proto object, and registers g2admin_detour_proto callback functions. </para>
        /// </summary>
        public void startup()
        {
            cleanup();

            _handle = g2_admin_detour_proto_initialize(_param);

            #region GDK Callback Registration
            register_callback(G2ADMIN_DETOUR_PROTO_CALLBACK.TYPE.on_connected, _p2_on_connected);
            register_callback(G2ADMIN_DETOUR_PROTO_CALLBACK.TYPE.on_disconnected, _p2_on_disconnected);
            register_callback(G2ADMIN_DETOUR_PROTO_CALLBACK.TYPE.on_receive_alive_check, _p2_on_receive_alive_check);
            register_callback(G2ADMIN_DETOUR_PROTO_CALLBACK.TYPE.on_receive_rest_api, _p2_on_receive_rest_api);
            #endregion

            g2_admin_detour_proto_startup(_handle);
        }

        /// <summary>
        /// @ cleanup
        /// <para>Deletes memory, and resource allocated through g2admin_detour_proto startup function.</para>
        /// <para>This should be called before the startup function call of g2admin_detour_proto object.</para>
        /// </summary>
        public void cleanup()
        {
            if (_handle != 0)
            {
                G2HADMIN_DP handle = _handle; _handle = 0;
                g2_admin_detour_proto_cleanup(handle);
                g2_admin_detour_proto_finalize(handle);
            }
        }

        /// <summary>
        /// @ set_listener
        /// <para>This method registers g2admin_detour_proto_listener function.</para>
        /// </summary>
        /// <param name="listener">listener function</param>
        public void set_listener(g2admin_detour_proto_listener listener)
        {
            _listener = listener;
        }

        /// <summary>
        /// @ options_dispatcher_iocp_use
        /// <para>It sets whether to use iocp dispatcher or not.</para>
        /// </summary>
        /// <param name="use">A bool value to notate enabling state</param>
        /// <param name="threads">A int value to thread count</param>
        /// <returns>If successful, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool options_dispatcher_iocp_use(bool use, int threads)
        {
            return g2_admin_detour_proto_options_dispatcher_iocp_use(_handle, use, threads);
        }

        /// <summary>
        /// @ options_prefetch_deoptions_session_timeout
        /// <para>It sets a session timeout.</para>
        /// </summary>
        /// <param name="timeout">A int value to session timeout</param>
        /// <returns>If successful, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool options_prefetch_deoptions_session_timeout(uint timeout)
        {
            return g2_admin_detour_proto_options_session_timeout(_handle, timeout);
        }

        /// <summary>
        /// @ connect
        /// <para>This method connects to administration service using network information which is passed as parameter.</para>
        /// </summary>
        /// <param name="ni">The structure wherein the administration service connection information is saved.</param>
        /// <param name="options">The structure wherein the options for service connection is saved. It has information about connection time out.</param>
        /// <param name="res">In this out parameter, connection result information will be stored.
        /// This parameter will contain error type id, and session id inforamation after the method call.
        /// The session id will only be valid when the connection has been established successfully.
        /// User can check error type id to figure out what was the reason for disconnection.
        /// </param>
        /// <returns>If a connection succeeds, it returns channel value; otherwise, it returns -1.</returns>
        public int connect(ref G2NETWORK_INFO ni, ref G2CONNECT_OPTIONS options, out G2CONNECT_RES res)
        {
            return g2_admin_detour_proto_connect(_handle, ref ni, ref options, out res);
        }

        /// <summary>
        /// @ connect_on_active_directory
        /// <para>This method connects to administration service. It use the account information associated with Active Directory.</para>
        /// </summary>
        /// <param name="ni">The structure wherein the administration service connection information is saved.</param>
        /// <param name="options">The structure wherein the options for service connection is saved. It has information about connection time out.</param>
        /// <param name="res">In this out parameter, connection result information will be stored.
        /// This parameter will contain error type id, and session id inforamation after the method call.
        /// The session id will only be valid when the connection has been established successfully.
        /// User can check error type id to figure out what was the reason for disconnection.
        /// </param>
        /// <returns>If a connection succeeds, it returns channel value; otherwise, it returns -1.</returns>
        public int connect_on_active_directory(ref G2NETWORK_INFO ni, ref G2CONNECT_OPTIONS options, out G2CONNECT_RES res)
        {
            return g2_admin_detour_proto_connect_on_active_directory(_handle, ref ni, ref options, out res);
        }

        /// <summary>
        /// @ disconnect
        /// <para>This method disconnects from administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value.</param>
        /// <param name="graceful">graceful disconnect.</param>
        /// <returns>If a disconnection succeeds, it returns true; otherwise, it returns false.</returns>
        public bool disconnect(int channel, bool graceful)
        {
            return g2_admin_detour_proto_disconnect(_handle, channel, graceful);
        }

        /// <summary>
        /// @ is_connecting
        /// <para>It checks whether it is connecting to the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If in the process of connecting, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool is_connecting(int channel)
        {
            return g2_admin_detour_proto_is_connecting(_handle, channel);
        }

        /// <summary>
        /// @ is_connected
        /// <para>It checks whether it is connected to the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If connected, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool is_connected(int channel)
        {
            return g2_admin_detour_proto_is_connected(_handle, channel);
        }

        /// <summary>
        /// @ is_disconnecting
        /// <para>It checks whether it is disconnecting from the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If in the process of disconnecting, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool is_disconnecting(int channel)
        {
            return g2_admin_detour_proto_is_disconnecting(_handle, channel);
        }

        /// <summary>
        /// @ is_disconnected
        /// <para>It checks whether it is disconnected from the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If disconnected, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool is_disconnected(int channel)
        {
            return g2_admin_detour_proto_is_disconnected(_handle, channel);
        }

        /// <summary>
        /// @ is_disconnectable
        /// <para>It checks whether it is connected or in the process of connecting to the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If connected or in the process of connecting, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool is_disconnectable(int channel)
        {
            return g2_admin_detour_proto_is_disconnectable(_handle, channel);
        }

        /// <summary>
        /// @ request_alive_check
        /// <para>It sends packets periodically to maintain the connection to the administration service.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <returns>If successful, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool request_alive_check(int channel, int check)
        {
            return g2_admin_detour_proto_request_alive_check(_handle, channel, check);
        }

        /// <summary>
        /// @ request_rest_api
        /// <para>This method requests the administration service rest api.</para>
        /// </summary>
        /// <param name="channel">connection channel value</param>
        /// <param name="req">structure to send restful api</param>
        /// <returns>If successful, it returns TRUE; otherwise, it returns FALSE.</returns>
        public bool request_rest_api(int channel, ref G2REST_API_REQUEST req)
        {
            G2REST_API_REQUEST_V1 r = req.to();
            bool ret = g2_admin_detour_proto_request_rest_api(_handle, channel, ref r);
            G2REST_API_REQUEST.release(ref r);
            return ret;
        }

        #region GDK Callback Handler
        private G2RESULT on_connected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
        {
            _listener.on_g2admin_detour_proto_connected(handle, (int)wparam);
            return 1;
        }
        private G2RESULT on_disconnected(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
        {
            G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT param = (G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT)Marshal.PtrToStructure((IntPtr)lparam, typeof(G2ADMIN_DETOUR_PROTO_PARAM_DISCONNECT));
            _listener.on_g2admin_detour_proto_disconnected(handle, (int)wparam, (G2DISCONNECT_REASON.TYPE)param.reason, (G2SERVICE_LOGIN_FAIL_REASON.TYPE)param.reason_user);
            return 1;
        }
        private G2RESULT on_receive_alive_check(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
        {
            _listener.on_g2admin_detour_proto_receive_response_alive_check(handle, (int)wparam, (int)lparam);
            return 1;
        }
        private G2RESULT on_receive_rest_api(G2HADMIN_DP handle, G2WPARAM wparam, G2LPARAM lparam, G2UPARAM uparam)
        {
            G2REST_API_RESPONSE_V1 p = (G2REST_API_RESPONSE_V1)Marshal.PtrToStructure((IntPtr)lparam, typeof(G2REST_API_RESPONSE_V1));
            G2REST_API_RESPONSE res = new G2REST_API_RESPONSE();
            res.from(p);
            _listener.on_g2admin_detour_proto_receive_rest_api(handle, (int)wparam, ref res);
            return 1;
        }

        #endregion
    }
}
