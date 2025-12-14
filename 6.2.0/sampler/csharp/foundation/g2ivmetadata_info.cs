using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;

namespace GDK
{
    using g2ivobjects_type = List<g2ivobject>;
    using object_counts_map = Dictionary<ushort, uint>;

    public class g2ivmetadata_info : IEquatable<g2ivmetadata_info>
    {
        #region const
        public const int INVALID_CHANNEL = -1;
        public const uint FRAME_KEY_UNDEFINED = G2IVMETADATA_INFO.FRAME_KEY_UNDEFINED;
        #endregion  // const

        public struct to_buf
        {
            public IntPtr objects_ptr;
            public uint   objects_len;
            public List<g2ivobject.to_buf> objects_buf;

            public void free()
            {
                if (objects_buf != null && objects_buf.Count > 0)
                {
                    foreach (var buf in objects_buf)
                    {
                        buf.free();
                    }
                    objects_buf.Clear();
                }
                if (objects_ptr != IntPtr.Zero && objects_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(objects_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        gc_handle.Free();
                        objects_ptr = IntPtr.Zero;
                        objects_len = 0;
                    }
                }
            }

            #region props
            public g2ivobjects_type objects
            {
                get
                {
                    g2ivobjects_type res = null;
                    var handle_ptr = objects_ptr;
                    var gc_handle  = GCHandle.FromIntPtr(handle_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var len = objects_len;
                        if (ptr != IntPtr.Zero && len > 0)
                        {
                            res = new g2ivobjects_type();
                            var sz = Marshal.SizeOf(typeof(G2IVOBJECT));
                            for (int idx = 0; idx < len; ++idx)
                            {
                                var obj_param = (G2IVOBJECT)Marshal.PtrToStructure(ptr + idx * sz, typeof(G2IVOBJECT));
                                var obj = new g2ivobject(ref obj_param);
                                res.Add(obj);
                            }
                        }
                    }
                    return res;
                }
            }
            #endregion  // props
        }

        public g2ivmetadata_info() { }
        public g2ivmetadata_info(g2ivmetadata_info r) { set(r); }
        public g2ivmetadata_info(ref G2IVMETADATA_INFO r) { from(ref r); }
        public void set(g2ivmetadata_info r)
        {
            if (r != null)
            {
                _channel = r._channel;
                _spot = r._spot;
                _objects = r._objects;
                _frame_key = r._frame_key;
            }
        }
        public void from(ref G2IVMETADATA_INFO r)
        {
            _channel = r._channel;
            _spot = r._spot;
            if (_objects != null)
            {
                var ptr = r._objects_ptr;
                var len = r._objects_len;
                if (ptr != IntPtr.Zero && len > 0)
                {
                    var sz = Marshal.SizeOf(typeof(G2IVOBJECT));
                    for (int idx = 0; idx < len; ++idx)
                    {
                        var obj_param = (G2IVOBJECT)Marshal.PtrToStructure(ptr + idx * sz, typeof(G2IVOBJECT));
                        var obj = new g2ivobject(ref obj_param);
                        _objects.Add(obj);
                    }
                }
            }
            _frame_key = r._frame_key;
        }
        public void to(ref G2IVMETADATA_INFO l, ref to_buf buf)
        {
            l._channel = _channel;
            l._spot = _spot;
            if (_objects != null && _objects.Count > 0)
            {
                buf.free();
                var len  = (uint)_objects.Count;
                var sz = Marshal.SizeOf(typeof(G2IVOBJECT));
                var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                var ptr = gc_handle.AddrOfPinnedObject();
                if (ptr != IntPtr.Zero)
                {
                    var objects_buf = new List<g2ivobject.to_buf>();
                    for (var idx = 0; idx < len; ++idx)
                    {
                        var obj = _objects[idx];
                        var param = default(G2IVOBJECT);
                        var param_buf = default(g2ivobject.to_buf);
                        obj.to(ref param, ref param_buf);
                        objects_buf.Add(param_buf);
                        Marshal.StructureToPtr(param, ptr + idx * sz, false);
                    }
                    l._objects_ptr = ptr;
                    l._objects_len = buf.objects_len = len;
                    buf.objects_ptr = GCHandle.ToIntPtr(gc_handle);
                    buf.objects_buf = objects_buf;
                }
            }
            else
            {
                l._objects_ptr = IntPtr.Zero;
                l._objects_len = 0;
            }
            l._frame_key = _frame_key;
        }
        public g2ivobject object_at(int index) => _objects?.ElementAt(index);
        public object_counts_map object_counts()
        {
            var res = new object_counts_map();
            foreach (var obj in _objects) ++res[obj.type];
            return res;
        }
        public void add_object(g2ivobject obj) => _objects?.Add(obj);
        public void add_objects(g2ivobjects_type objs) => _objects?.AddRange(objs);
        public void clear_objects() => _objects?.Clear();

        #region overrides
        public bool Equals(g2ivmetadata_info other) => this == other;
        public override bool Equals(object obj) => Equals((g2ivmetadata_info)obj);
        public override int GetHashCode() => base.GetHashCode();
        #endregion  // overrides

        #region props
        public int channel { get => _channel; set => _channel = value; }
        public G2SPOT spot { get => _spot; set => _spot = value; }
        public g2ivobjects_type objects { get => _objects; set => _objects = value; }
        public uint frame_key { get => _frame_key; set => _frame_key = value; }
        #endregion  // props
        #region operator
        public static bool operator ==(g2ivmetadata_info lhs, g2ivmetadata_info rhs)
        {
            return ReferenceEquals(lhs, rhs) ? true
                                             : lhs._channel == rhs._channel &&
                                               lhs._spot == rhs._spot &&
                                               lhs._objects.SequenceEqual(rhs._objects) &&
                                               lhs._frame_key == rhs._frame_key;
        }
        public static bool operator !=(g2ivmetadata_info lhs, g2ivmetadata_info rhs) => !(lhs == rhs);
        #endregion  // operator
        protected int _channel = INVALID_CHANNEL;
        protected G2SPOT _spot = G2SPOT.create();
        protected g2ivobjects_type _objects = new g2ivobjects_type();
        protected uint _frame_key = FRAME_KEY_UNDEFINED;
    }
}
