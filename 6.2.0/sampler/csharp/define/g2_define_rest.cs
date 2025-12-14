using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

namespace GDK
{
    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_HEADERS
    {
        [StructLayout(LayoutKind.Sequential)]
        public struct HEADER
        {
            public G2STRING_VL _key;
            public G2STRING_VL _value;

            public static Type Type { get { return typeof(HEADER); } }
            public static int Size { get { return Marshal.SizeOf(typeof(HEADER)); } }
        }
        public IntPtr _ptr;
        public uint _len;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_BODY
    {
        public IntPtr _ptr;
        public uint _len;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_REQUEST_V1
    {
        public G2STRING_VL _method;
        public G2STRING_VL _uri;
        public G2REST_API_HEADERS _headers;
        public G2REST_API_BODY _body;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_REQUEST
    {
        public enum METHOD
        {
            UNKNOWN = 0,
            OPTIONS,
            GET,
            HEAD,
            POST,
            PUT,
            DELETE,
            TRACE,
            CONNECT,
        }
        public string _method;
        public string _uri;
        public Dictionary<string, string> _headers;
        public byte[] _body;

        public void set_method(METHOD method)
        {
            _method = String.Format("{0}", method);
        }
        public G2REST_API_REQUEST_V1 to()
        {
            G2REST_API_REQUEST_V1 req = new G2REST_API_REQUEST_V1();
            req._method._ptr = Marshal.StringToHGlobalUni(_method);
            req._method._len = (uint)(_method != null ? _method.Length : 0);
            req._uri._ptr = Marshal.StringToHGlobalUni(_uri);
            req._uri._len = (uint)(_uri != null ? _uri.Length : 0);
            req._headers._ptr = Marshal.AllocHGlobal(G2REST_API_HEADERS.HEADER.Size * _headers.Count);
            req._headers._len = (uint)_headers.Count;
            int offset = 0;
            foreach (KeyValuePair<string, string> pair in _headers)
            {
                G2REST_API_HEADERS.HEADER header = new G2REST_API_HEADERS.HEADER();
                header._key._ptr = Marshal.StringToHGlobalUni(pair.Key);
                header._key._len = (uint)(pair.Key != null ? pair.Key.Length : 0);
                header._value._ptr = Marshal.StringToHGlobalUni(pair.Value);
                header._value._len = (uint)(pair.Value != null ? pair.Value.Length : 0);
                IntPtr header_ptr = new IntPtr(req._headers._ptr.ToInt32() + offset);
                Marshal.StructureToPtr(header, header_ptr, true);
                offset += G2REST_API_HEADERS.HEADER.Size;
            }
            req._body._ptr = Marshal.AllocHGlobal(_body.Length);
            req._body._len = (uint)(_body != null ? _body.Length : 0);
            Marshal.Copy(_body, 0, req._body._ptr, (int)req._body._len);
            return req;
        }
        public static void release(ref G2REST_API_REQUEST_V1 req)
        {
            Marshal.FreeHGlobal(req._method._ptr);
            Marshal.FreeHGlobal(req._uri._ptr);
            for (int i = 0, offset = 0; i < req._headers._len; ++i, offset += G2REST_API_HEADERS.HEADER.Size)
            {
                IntPtr ptr = new IntPtr(req._headers._ptr.ToInt32() + offset);
                G2REST_API_HEADERS.HEADER header = (G2REST_API_HEADERS.HEADER)Marshal.PtrToStructure(ptr, G2REST_API_HEADERS.HEADER.Type);
                Marshal.FreeHGlobal(header._key._ptr);
                Marshal.FreeHGlobal(header._value._ptr);
            }
            Marshal.FreeHGlobal(req._headers._ptr);
            Marshal.FreeHGlobal(req._body._ptr);
        }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_RESPONSE_V1
    {
        public G2STRING_VL _status;
        public G2REST_API_HEADERS _headers;
        public G2REST_API_BODY _body;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct G2REST_API_RESPONSE
    {
        public enum STATUS_CODE
        {
            UNKNOWN = 0,
            CONTINUE = 100,
            SWITCHING_PROTOCOLS = 101,
            OK = 200,
            CREATED = 201,
            ACCEPTED = 202,
            NON_AUTHORITATIVE_INFORMATION = 203,
            NO_CONTENT = 204,
            NOT_MODIFIED = 304,
            BAD_REQUEST = 400,
            UNAUTHORIZED = 401,
            FORBIDDEN = 403,
            NOT_FOUND = 404,
            METHOD_NOT_ALLOWED = 405,
            INTERNAL_SERVER_ERROR = 500,
        }
        public string _status;
        public Dictionary<string, string> _headers;
        public byte[] _body;

        public STATUS_CODE code
        {
            get
            {
                ushort _code;
                if (g2foundation.g2_rest_string_code_to_number_code(_status, out _code))
                {
                    return (STATUS_CODE)_code;
                }
                return STATUS_CODE.UNKNOWN;
            }
        }
        public void from(G2REST_API_RESPONSE_V1 resp)
        {
            _status = resp._status.str;
            _headers = new Dictionary<string, string>();
            for (int i = 0; i < resp._headers._len; ++i)
            {
                IntPtr ptr = new IntPtr(resp._headers._ptr.ToInt32() + G2REST_API_HEADERS.HEADER.Size * i);
                G2REST_API_HEADERS.HEADER header = (G2REST_API_HEADERS.HEADER)Marshal.PtrToStructure(ptr, G2REST_API_HEADERS.HEADER.Type);
                _headers[header._key.str] = header._value.str;
            }
            _body = new byte[resp._body._len];
            if (resp._body._ptr != IntPtr.Zero && resp._body._len > 0)
            {
                Marshal.Copy(resp._body._ptr, _body, 0, (int)resp._body._len);
            }
        }
    }
}