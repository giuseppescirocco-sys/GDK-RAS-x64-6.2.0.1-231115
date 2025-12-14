using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.InteropServices;

namespace GDK
{
    public class g2ivobject : IEquatable<g2ivobject>
    {
        #region const
        public const int INVALID_ID = G2IVOBJECT.INVALID_ID;
        public const int ANY_VALUE = G2IVOBJECT.ANY_VALUE;

        public const ushort UNKNOWN_TYPE = G2IVOBJECT.TYPE.UNKNOWN;
        public const ushort HUMAN = G2IVOBJECT.TYPE.HUMAN;
        public const ushort VEHICLE = G2IVOBJECT.TYPE.VEHICLE;
        public const ushort BICYCLE = G2IVOBJECT.TYPE.BICYCLE;
        public const ushort TRAIN = G2IVOBJECT.TYPE.TRAIN;
        public const ushort PET = G2IVOBJECT.TYPE.PET;
        public const ushort SHIP = G2IVOBJECT.TYPE.SHIP;
        public const ushort MAX_TYPE = G2IVOBJECT.TYPE.MAX_TYPE;
        public const ushort SUPPORTED_MAX_TYPE = G2IVOBJECT.TYPE.SUPPORTED_MAX_TYPE;
        public const ushort FACE = G2IVOBJECT.TYPE.FACE;
        public const ushort ANY_TYPE = G2IVOBJECT.TYPE.ANY_TYPE;

        public const ushort BLACK = G2IVOBJECT.COLOR.BLACK;
        public const ushort WHITE = G2IVOBJECT.COLOR.WHITE;
        public const ushort GRAY = G2IVOBJECT.COLOR.GRAY;
        public const ushort RED = G2IVOBJECT.COLOR.RED;
        public const ushort YELLOW = G2IVOBJECT.COLOR.YELLOW;
        public const ushort GREEN = G2IVOBJECT.COLOR.GREEN;
        public const ushort BLUE = G2IVOBJECT.COLOR.BLUE;
        public const ushort MAGENTA = G2IVOBJECT.COLOR.MAGENTA;
        public const ushort BROWN = G2IVOBJECT.COLOR.BROWN;
        public const ushort MAX_COLOR = G2IVOBJECT.COLOR.MAX_COLOR;
        public const ushort SUPPORTED_MAX_COLOR = G2IVOBJECT.COLOR.SUPPORTED_MAX_COLOR;
        public const ushort ANY_COLOR = G2IVOBJECT.COLOR.ANY_COLOR;

        public const ushort UNKNOWN_STATUS = G2IVOBJECT.STATUS.UNKNOWN;
        public const ushort LEFT = G2IVOBJECT.STATUS.LEFT;
        public const ushort REMOVED = G2IVOBJECT.STATUS.REMOVED;
        public const ushort MAX_STATUS = G2IVOBJECT.STATUS.MAX_STATUS;

        public const ushort UNKNOWN_DIRECTION = G2IVOBJECT.DIRECTION.UNKNOWN;
        public const ushort NORTH = G2IVOBJECT.DIRECTION.NORTH;
        public const ushort NORTH_EAST = G2IVOBJECT.DIRECTION.NORTH_EAST;
        public const ushort EAST = G2IVOBJECT.DIRECTION.EAST;
        public const ushort SOUTH_EAST = G2IVOBJECT.DIRECTION.SOUTH_EAST;
        public const ushort SOUTH = G2IVOBJECT.DIRECTION.SOUTH;
        public const ushort SOUTH_WEST = G2IVOBJECT.DIRECTION.SOUTH_WEST;
        public const ushort WEST = G2IVOBJECT.DIRECTION.WEST;
        public const ushort NORTH_WEST = G2IVOBJECT.DIRECTION.NORTH_WEST;
        public const ushort MAX_DIRECTION = G2IVOBJECT.DIRECTION.MAX_DIRECTION;
        public const ushort SUPPORTED_MAX_DIRECTION = G2IVOBJECT.DIRECTION.SUPPORTED_MAX_DIRECTION;
        public const ushort ANY_DIRECTION = G2IVOBJECT.DIRECTION.ANY_DIRECTION;
        #endregion  // const

        public struct color_info_type : IEquatable<color_info_type>
        {
            public static color_info_type create() => new color_info_type(BLACK, G2COLOR.G2RGB_COLOR.create(), 1F);
            public color_info_type(ushort color, G2COLOR.G2RGB_COLOR rgb, float probability = 1.0F)
            {
                _color = color;
                _rgb_color = rgb;
                _probability = probability;
            }
            public color_info_type(ushort color, float probability = 1.0F)
                : this(color, G2COLOR.to_rgb_color(color), probability) { }
            public color_info_type(G2COLOR.G2RGB_COLOR rgb)
                : this(G2COLOR.to_enum_color(rgb), rgb, 1.0F) { }

            #region overrides
            public bool Equals(color_info_type other) => this == other;
            public override bool Equals(object obj) => Equals((color_info_type)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region operator
            public static bool operator ==(color_info_type lhs, color_info_type rhs)
            {
                return lhs._color == rhs._color &&
                       lhs._rgb_color == rhs._rgb_color &&
                       lhs._probability == rhs._probability;
            }
            public static bool operator !=(color_info_type lhs, color_info_type rhs) => !(lhs == rhs);
            #endregion  // operator

            private ushort _color;
            private G2COLOR.G2RGB_COLOR _rgb_color;
            private float _probability;
        }
        public struct face_info_type : IEquatable<face_info_type>
        {
            #region const
            public static sbyte FACE_INFO_UNDEFINED = G2IVOBJECT.G2FACEINFO.UNDEFINED;
            public static sbyte FACE_INFO_FALSE = G2IVOBJECT.G2FACEINFO.FALSE;
            public static sbyte FACE_INFO_TRUE = G2IVOBJECT.G2FACEINFO.TRUE;
            #endregion  // const

            public static face_info_type create() => new face_info_type(FACE_INFO_UNDEFINED);
            public face_info_type(sbyte mask_on) => _mask_on = mask_on;
            public face_info_type(face_info_type rhs) : this(rhs.mask_on) { }
            public void from(ref G2IVOBJECT.G2FACEINFO r)
            {
                _mask_on = r.mask_on;
            }
            public void to(ref G2IVOBJECT.G2FACEINFO l)
            {
                l.mask_on = _mask_on;
            }
            public void clear() => _mask_on = FACE_INFO_UNDEFINED;

            #region overrides
            public bool Equals(face_info_type other) => this == other;
            public override bool Equals(object obj) => Equals((face_info_type)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides

            #region props
            public sbyte mask_on { get => _mask_on; set => _mask_on = value; }
            #endregion  // props

            #region operator
            public static bool operator ==(face_info_type lhs, face_info_type rhs)
            {
                return lhs._mask_on == rhs._mask_on;
            }
            public static bool operator !=(face_info_type lhs, face_info_type rhs) => !(lhs == rhs);
            #endregion  // operator

            #region conversion
            public static implicit operator sbyte(face_info_type obj) => obj._mask_on;
            public static implicit operator face_info_type(sbyte mask_on) => new face_info_type(mask_on);
            #endregion  // conversion

            private sbyte _mask_on;
        }
        public struct to_buf
        {
            public IntPtr rgb_colors_ptr;
            public uint rgb_colors_len;
            public IntPtr events_ptr;
            public uint events_len;
            public IntPtr colors_ptr;
            public uint colors_len;
            public IntPtr color_probabilities_ptr;
            public uint color_probabilities_len;

            public void free()
            {
                if (rgb_colors_ptr != IntPtr.Zero && rgb_colors_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(rgb_colors_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        gc_handle.Free();
                        rgb_colors_ptr = IntPtr.Zero;
                        rgb_colors_len = 0;
                    }
                }
                if (events_ptr != IntPtr.Zero && events_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(events_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        gc_handle.Free();
                        events_ptr = IntPtr.Zero;
                        events_len = 0;
                    }
                }
                if (colors_ptr != IntPtr.Zero && colors_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(colors_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        gc_handle.Free();
                        colors_ptr = IntPtr.Zero;
                        colors_len = 0;
                    }
                }
                if (color_probabilities_ptr != IntPtr.Zero && color_probabilities_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(color_probabilities_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        gc_handle.Free();
                        color_probabilities_ptr = IntPtr.Zero;
                        color_probabilities_len = 0;
                    }
                }
            }

            #region props
            public List<G2COLOR.G2RGB_COLOR> rgb_colors
            {
                get
                {
                    List<G2COLOR.G2RGB_COLOR> res = null;
                    var gc_handle = GCHandle.FromIntPtr(rgb_colors_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var len = rgb_colors_len;
                        if (ptr != IntPtr.Zero && len > 0)
                        {
                            res = new List<G2COLOR.G2RGB_COLOR>();
                            var sz = Marshal.SizeOf(typeof(G2COLOR.G2RGB_COLOR));
                            for (int idx = 0; idx < len; ++idx)
                            {
                                var rgb = (G2COLOR.G2RGB_COLOR)Marshal.PtrToStructure(ptr + idx * sz, typeof(G2COLOR.G2RGB_COLOR));
                                res.Add(rgb);
                            }
                        }
                    }
                    return res;
                }
            }
            public HashSet<int> events
            {
                get
                {
                    HashSet<int> res = null;
                    var gc_handle = GCHandle.FromIntPtr(events_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var len = events_len;
                        if (ptr != IntPtr.Zero && len > 0)
                        {
                            res = new HashSet<int>();
                            var sz = Marshal.SizeOf(typeof(Int32));
                            for (int idx = 0; idx < len; ++idx)
                            {
                                var evt = Marshal.ReadInt32(ptr + idx * sz);
                                res.Add(evt);
                            }
                        }
                    }
                    return res;
                }
            }
            public List<ushort> colors
            {
                get
                {
                    List<ushort> res = null;
                    var gc_handle = GCHandle.FromIntPtr(colors_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var len = colors_len;
                        if (ptr != IntPtr.Zero && len > 0)
                        {
                            res = new List<ushort>();
                            var sz = Marshal.SizeOf(typeof(ushort));
                            for (int idx = 0; idx < len; ++idx)
                            {
                                var color = (ushort)Marshal.PtrToStructure(ptr + idx * sz, typeof(ushort));
                                res.Add(color);
                            }
                        }
                    }
                    return res;
                }
            }
            public List<float> color_probabilities
            {
                get
                {
                    List<float> res = null;
                    var gc_handle = GCHandle.FromIntPtr(color_probabilities_ptr);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var len = color_probabilities_len;
                        if (ptr != IntPtr.Zero && len > 0)
                        {
                            res = new List<float>();
                            var sz = Marshal.SizeOf(typeof(float));
                            for (int idx = 0; idx < len; ++idx)
                            {
                                var probability = (float)Marshal.PtrToStructure(ptr + idx * sz, typeof(float));
                                res.Add(probability);
                            }
                        }
                    }
                    return res;
                }
            }
            #endregion  // props
        }

        public g2ivobject() { }
        public g2ivobject(g2ivobject r)
        {
            if (!ReferenceEquals(r, null))
            {
                _id = r._id;
                _tracking_id = r._tracking_id;
                _type = r._type;
                _direction = r._direction;
                _confidence = r._confidence;
                _bounding_box = r._bounding_box;
                _bounding_box_color = r._bounding_box_color;
                _rgb_colors = r._rgb_colors;
                _events = r._events;
                _colors = r._colors;
                _color_probabilities = r._color_probabilities;
                _face_info = r._face_info;
            }
        }
        public g2ivobject(ref G2IVOBJECT r)
        {
            from(ref r);
        }
        public void from(ref G2IVOBJECT r)
        {
            _id = r._id;
            _tracking_id = r._tracking_id;
            _type = r._type;
            _direction = r._direction;
            _confidence = r._confidence;
            _bounding_box = r._bounding_box;
            _bounding_box_color = r._bounding_box_color;
            if (_rgb_colors != null && r._rgb_colors_ptr != IntPtr.Zero && r._rgb_colors_len > 0)
            {
                _rgb_colors.Clear();
                var sz = Marshal.SizeOf(typeof(G2COLOR.G2RGB_COLOR));
                for (int idx = 0; idx < r._rgb_colors_len; ++idx)
                {
                    var rgb = (G2COLOR.G2RGB_COLOR)Marshal.PtrToStructure(r._rgb_colors_ptr + idx * sz, typeof(G2COLOR.G2RGB_COLOR));
                    _rgb_colors.Add(rgb);
                }
            }
            _status = r._status;
            if (_events != null && r._events_ptr != IntPtr.Zero && r._events_len > 0)
            {
                _events.Clear();
                var sz = Marshal.SizeOf(typeof(Int32));
                for (int idx = 0; idx < r._events_len; ++idx)
                {
                    var evt = Marshal.ReadInt32(r._events_ptr + idx * sz);
                    _events.Add(evt);
                }
            }
            if (_colors != null && r._colors_ptr != IntPtr.Zero && r._colors_len > 0)
            {
                _colors.Clear();
                var sz = Marshal.SizeOf(typeof(ushort));
                for (int idx = 0; idx < r._colors_len; ++idx)
                {
                    var color = (ushort)Marshal.PtrToStructure(r._colors_ptr + idx * sz, typeof(ushort));
                    _colors.Add(color);
                }
            }
            if (_color_probabilities != null && r._color_probabilities_ptr != IntPtr.Zero && r._color_probabilities_len > 0)
            {
                _color_probabilities.Clear();
                var sz = Marshal.SizeOf(typeof(float));
                for (int idx = 0; idx < r._color_probabilities_len; ++idx)
                {
                    var probablility = (float)Marshal.PtrToStructure(r._color_probabilities_ptr + idx * sz, typeof(float));
                    _color_probabilities.Add(probablility);
                }
            }
            _face_info.from(ref r._face_info);
        }

        public void to(ref G2IVOBJECT l, ref to_buf buf)
        {
            l._id = _id;
            l._tracking_id = _tracking_id;
            l._type = _type;
            l._direction = _direction;
            l._confidence = _confidence;
            l._bounding_box = _bounding_box;
            l._bounding_box_color = _bounding_box_color;
            if (_rgb_colors != null && _rgb_colors.Count > 0)
            {
                if (buf.rgb_colors_ptr == IntPtr.Zero)
                {
                    var len = (uint)_rgb_colors.Count;
                    var sz = Marshal.SizeOf(typeof(G2COLOR.G2RGB_COLOR));
                    var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        for (int idx = 0; idx < len; ++idx)
                        {
                            var param = _rgb_colors[idx];
                            Marshal.StructureToPtr(param, ptr + idx * sz, false);
                        }
                        l._rgb_colors_ptr = ptr;
                        l._rgb_colors_len = buf.rgb_colors_len = len;
                        buf.rgb_colors_ptr = GCHandle.ToIntPtr(gc_handle);
                    }
                }
            }
            else
            {
                l._rgb_colors_ptr = buf.rgb_colors_ptr = IntPtr.Zero;
                l._rgb_colors_len = buf.rgb_colors_len = 0;
            }
            l._status = _status;
            if (_events != null && _events.Count > 0)
            {
                var event_param_buf = new List<int>(_events);
                if (buf.events_ptr == IntPtr.Zero)
                {
                    var len = (uint)_events.Count;
                    var sz = Marshal.SizeOf(typeof(int));
                    var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        var evtlist = new List<int>(_events);
                        for (int idx = 0; idx < len; ++idx)
                        {
                            var evt = evtlist[idx];
                            Marshal.WriteInt32(ptr + idx * sz, evt);
                        }
                        l._events_ptr = ptr;
                        l._events_len = buf.events_len = len;
                        buf.events_ptr = GCHandle.ToIntPtr(gc_handle);
                    }
                }
            }
            else
            {
                l._events_ptr = buf.events_ptr = IntPtr.Zero;
                l._events_len = buf.events_len = 0;
            }
            if (_colors != null && _colors.Count > 0)
            {
                if (l._colors_ptr == IntPtr.Zero)
                {
                    var len = (uint)_colors.Count;
                    var sz = Marshal.SizeOf(typeof(ushort));
                    var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        for (int idx = 0; idx < len; ++idx)
                        {
                            var color = _colors[idx];
                            Marshal.StructureToPtr(color, ptr + idx * sz, false);
                        }
                        l._colors_ptr = ptr;
                        l._colors_len = buf.colors_len = len;
                        buf.colors_ptr = GCHandle.ToIntPtr(gc_handle);
                    }
                }
            }
            else
            {
                l._colors_ptr = buf.colors_ptr = IntPtr.Zero;
                l._colors_len = buf.colors_len = 0;
            }
            if (_color_probabilities != null && _color_probabilities.Count > 0)
            {
                if (l._color_probabilities_ptr == IntPtr.Zero)
                {
                    var len = (uint)_color_probabilities.Count;
                    var sz = Marshal.SizeOf(typeof(float));
                    var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                    if (gc_handle.IsAllocated)
                    {
                        var ptr = gc_handle.AddrOfPinnedObject();
                        for (int idx = 0; idx < len; ++idx)
                        {
                            var prob = _color_probabilities[idx];
                            Marshal.StructureToPtr(prob, ptr + idx * sz, false);
                        }
                        l._color_probabilities_ptr = ptr;
                        l._color_probabilities_len = buf.color_probabilities_len = len;
                        buf.color_probabilities_ptr = GCHandle.ToIntPtr(gc_handle);
                    }
                }
            }
            else
            {
                l._color_probabilities_ptr = buf.color_probabilities_ptr = IntPtr.Zero;
                l._color_probabilities_len = buf.color_probabilities_len = 0;
            }
            _face_info.to(ref l._face_info);
        }

        public bool has_event(int event_) => _events.Contains(event_);

        public void add_rgb_color(G2COLOR.G2RGB_COLOR color)
        {
            if (color != null)
            {
                _rgb_colors.Add(color);
                _colors.Add(G2COLOR.to_enum_color(color));
                _color_probabilities.Add(1.0F);
            }
        }
        public ushort color(int i) => _colors[i];
        public void add_color(ushort color, float probability = 1.0F)
        {
            if (MAX_COLOR <= color) color = BLACK;
            _rgb_colors.Add(G2COLOR.to_rgb_color(color));
            _colors.Add(color);
            _color_probabilities.Add(probability);
        }
        public void clear_color_infos()
        {
            _rgb_colors?.Clear();
            _colors?.Clear();
            _color_probabilities?.Clear();
        }
        public void copy_color_infos(g2ivobject r)
        {
            if (r != null)
            {
                _rgb_colors = new List<G2COLOR.G2RGB_COLOR>(r._rgb_colors);
                _colors = new List<ushort>(r._colors);
                _color_probabilities = new List<float>(r._color_probabilities);
            }
        }
        #region overrides
        public bool Equals(g2ivobject other) => this == other;
        public override bool Equals(object obj) => Equals((g2ivobject)obj);
        public override int GetHashCode() => base.GetHashCode();
        #endregion  // overrides

        #region props
        public int id { get => _id; set => _id = value; }
        public int tracking_id { get => _tracking_id; set => _tracking_id = value; }
        public ushort type { get => _type; set => _type = value; }
        public short direction { get => _direction; set => _direction = value; }
        public float confidence { get => _confidence; set => _confidence = value; }
        public G2SHAPE.G2RECTANGLEF32 bounding_box { get => _bounding_box; set => _bounding_box = value; }
        public G2COLOR.G2RGB_COLOR bounding_box_color { get => _bounding_box_color; set => _bounding_box_color = value; }
        public List<G2COLOR.G2RGB_COLOR> rgb_colors { get => _rgb_colors; set => _rgb_colors = value; }
        public ushort status { get => _status; set => _status = value; }
        public HashSet<int> events { get => _events; set => _events = value; }
        public List<ushort> colors { get => _colors; set => _colors = value; }
        public List<float> color_probabilities { get => _color_probabilities; set => _color_probabilities = value; }
        public face_info_type face_info { get => _face_info; set => _face_info = value; }
        #endregion  // props

        #region operator
        public static bool operator ==(g2ivobject lhs, g2ivobject rhs)
        {
            return lhs._id == rhs._id &&
                   lhs._tracking_id == rhs._tracking_id &&
                   lhs._type == rhs._type &&
                   lhs._direction == rhs._direction &&
                   lhs._confidence == rhs._confidence &&
                   lhs._bounding_box == rhs._bounding_box &&
                   lhs._bounding_box_color == rhs._bounding_box_color &&
                   lhs._rgb_colors.SequenceEqual(rhs._rgb_colors) &&
                   lhs._status == rhs._status &&
                   lhs._events.Count == rhs._events.Count &&
                   lhs._events.All((levt) => rhs._events.Any((revt) => revt.Equals(levt))) &&
                   lhs._colors.SequenceEqual(rhs._colors) &&
                   lhs._color_probabilities.SequenceEqual(rhs._color_probabilities) &&
                   lhs._face_info == rhs._face_info;
        }
        public static bool operator !=(g2ivobject lhs, g2ivobject rhs) => !(lhs == rhs);
        #endregion  // operator

        protected int _id = INVALID_ID;
        protected int _tracking_id = INVALID_ID;
        protected ushort _type = UNKNOWN_TYPE;
        protected short _direction = (short)UNKNOWN_DIRECTION;
        protected float _confidence = 0.0F;
        protected G2SHAPE.G2RECTANGLEF32 _bounding_box = G2SHAPE.G2RECTANGLEF32.create();
        protected G2COLOR.G2RGB_COLOR _bounding_box_color = new G2COLOR.G2RGB_COLOR(0, 0, 0, 0);
        protected List<G2COLOR.G2RGB_COLOR> _rgb_colors = new List<G2COLOR.G2RGB_COLOR>();
        protected ushort _status = UNKNOWN_STATUS;
        protected HashSet<int> _events = new HashSet<int>();
        protected List<ushort> _colors = new List<ushort>();
        protected List<float> _color_probabilities = new List<float>();
        protected face_info_type _face_info = new face_info_type();
    }
}
