using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

namespace GDK
{
    public partial struct G2SHAPE
    {
        #region const
        public const int SHAPE_INVALID = TYPE.INVALID;
        public const int SHAPE_POINT = TYPE.POINT;
        public const int SHAPE_LINE = TYPE.LINE;
        public const int SHAPE_RECTANGLE = TYPE.RECTANGLE;
        public const int SHAPE_POLYGON = TYPE.POLYGON;
        public const int SHAPE_POINTF32 = TYPE.POINTF32;
        public const int SHAPE_LINEF32 = TYPE.LINEF32;
        public const int SHAPE_RECTANGLEF32 = TYPE.RECTANGLEF32;
        public const int SHAPE_POLYGONF32 = TYPE.POLYGONF32;
        #endregion  // const

        public partial struct BASE
        {
            public BASE(sbyte type) => _type = type;
            public static BASE create() => new BASE(SHAPE_INVALID);
        };

        public partial struct G2POINT : IEquatable<G2POINT>
        {
            public G2POINT(int x, int y)
            {
                _base = new BASE(SHAPE_POINT);
                _x = x;
                _y = y;
            }
            public static G2POINT create() => new G2POINT(0, 0);
            public void set(int x, int y) { _x = x; _y = y; }
            public void offset_by(int x, int y) { _x += x; _y += y; }
            public void offset_by(G2POINT point) => offset_by(point.x, point.y);
            #region overrides
            public bool Equals(G2POINT other) => this == other;
            public override bool Equals(object obj) => Equals((G2POINT)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public int x { get => _x; set => _x = value; }
            public int y { get => _y; set => _y = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2POINT lhs, G2POINT rhs)
            {
                return lhs._x == rhs._x && lhs._y == rhs._y;
            }
            public static bool operator !=(G2POINT lhs, G2POINT rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2POINTF32 : IEquatable<G2POINTF32>
        {
            public G2POINTF32(float x, float y)
            {
                _base = new BASE(SHAPE_POINTF32);
                _x = x;
                _y = y;
            }
            public static G2POINTF32 create() => new G2POINTF32(0F, 0F);
            public void set(float x, float y) { _x = x; _y = y; }
            public void offset_by(float x, float y) { _x += x; _y += y; }
            public void offset_by(G2POINTF32 point) => offset_by(point.x, point.y);
            #region overrides
            public bool Equals(G2POINTF32 other) => this == other;
            public override bool Equals(object obj) => Equals((G2POINTF32)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public float x { get => _x; set => _x = value; }
            public float y { get => _y; set => _y = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2POINTF32 lhs, G2POINTF32 rhs)
            {
                return lhs._x == rhs._x && lhs._y == rhs._y;
            }
            public static bool operator !=(G2POINTF32 lhs, G2POINTF32 rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2LINE : IEquatable<G2LINE>
        {
            public G2LINE(int x1, int y1, int x2, int y2)
            {
                _base = new BASE(SHAPE_LINE);
                _start = new G2POINT(x1, y1);
                _end = new G2POINT(x2, y2);
            }
            public G2LINE(G2POINT start, G2POINT end) : this(start._x, start._y, end._x, end._y) { }
            public static G2LINE create() => new G2LINE(G2POINT.create(), G2POINT.create());
            public void set(G2POINT start, G2POINT end)
            {
                _start = start;
                _end = end;
            }
            public void offset_by(G2POINT point)
            {
                _start.offset_by(point);
                _end.offset_by(point);
            }
            public G2RECTANGLE make_rectangle()
            {
                var res = new G2RECTANGLE();
                if (_start.x != _end.x && _start.y != _end.y)
                {
                    var l = Math.Min(_start.x, _end.x);
                    var r = Math.Max(_start.x, _end.x);
                    var t = Math.Min(_start.y, _end.y);
                    var b = Math.Max(_start.y, _end.y);
                    res.set(new G2POINT(l, t), new G2POINT(r, b));
                }
                return res;
            }
            public int length()
            {
                var dx = Math.Abs(_start.x - _end.x);
                var dy = Math.Abs(_start.y - _end.y);
                return (int)Math.Round(Math.Sqrt(dx ^ 2 + dy ^ 2));
            }
            #region overrides
            public bool Equals(G2LINE other) => this == other;
            public override bool Equals(object obj) => Equals((G2LINE)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public G2POINT start { get => _start; set => _start = value; }
            public G2POINT end { get => _end; set => _end = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2LINE lhs, G2LINE rhs)
            {
                return lhs._start == rhs._start && lhs._end == rhs._end;
            }
            public static bool operator !=(G2LINE lhs, G2LINE rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2LINEF32 : IEquatable<G2LINEF32>
        {
            public G2LINEF32(float x1, float y1, float x2, float y2)
            {
                _base = new BASE(SHAPE_LINEF32);
                _start = new G2POINTF32(x1, y1);
                _end = new G2POINTF32(x2, y2);
            }
            public G2LINEF32(G2POINTF32 start, G2POINTF32 end) : this(start._x, start._y, end._x, end._y) { }
            public static G2LINEF32 create() => new G2LINEF32(G2POINTF32.create(), G2POINTF32.create());
            public void set(G2POINTF32 start, G2POINTF32 end)
            {
                _start = start;
                _end = end;
            }
            public void offset_by(G2POINTF32 point)
            {
                _start.offset_by(point);
                _end.offset_by(point);
            }
            public G2RECTANGLEF32 make_rectangle()
            {
                var res = G2RECTANGLEF32.create();
                if (_start.x != _end.x && _start.y != _end.y)
                {
                    var l = Math.Min(_start.x, _end.x);
                    var r = Math.Max(_start.x, _end.x);
                    var t = Math.Min(_start.y, _end.y);
                    var b = Math.Max(_start.y, _end.y);
                    res.set(new G2POINTF32(l, t), new G2POINTF32(r, b));
                }
                return res;
            }
            public float length()
            {
                var dx = Math.Abs(_start.x - _end.x);
                var dy = Math.Abs(_start.y - _end.y);
                return (float)Math.Round(Math.Sqrt(dx * dx + dy * dy));
            }
            #region overrides
            public bool Equals(G2LINEF32 other) => this == other;
            public override bool Equals(object obj) => Equals((G2LINEF32)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public G2POINTF32 start { get => _start; set => _start = value; }
            public G2POINTF32 end { get => _end; set => _end = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2LINEF32 lhs, G2LINEF32 rhs)
            {
                return ReferenceEquals(lhs, rhs) ? true
                                                 : lhs._start == rhs._start &&
                                                   lhs._end == rhs._end;
            }
            public static bool operator !=(G2LINEF32 lhs, G2LINEF32 rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2RECTANGLE : IEquatable<G2RECTANGLE>
        {
            public G2RECTANGLE(int x1, int y1, int x2, int y2)
            {
                _base = new BASE(SHAPE_RECTANGLE);
                _left_top = new G2POINT(x1, y1);
                _bottom_right = new G2POINT(x2, y2);
            }
            public G2RECTANGLE(G2POINT lt, G2POINT br) : this(lt._x, lt._y, br._x, br._y) { }
            public void set(G2POINT lt, G2POINT br)
            {
                _left_top = lt;
                _bottom_right = br;
            }
            public void offset_by(G2POINT point)
            {
                _left_top.offset_by(point);
                _bottom_right.offset_by(point);
            }
            public g2polygon make_polygon()
            {
                var res = new g2polygon();
                res.add_point(_left_top);
                res.add_point(new G2POINT(_left_top.x, _bottom_right.y));
                res.add_point(_bottom_right);
                res.add_point(new G2POINT(_bottom_right.x, _left_top.y));
                return res;
            }
            #region overrides
            public bool Equals(G2RECTANGLE other) => this == other;
            public override bool Equals(object obj) => Equals((G2RECTANGLE)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public G2POINT left_top { get => _left_top; set => _left_top = value; }
            public G2POINT bottom_right { get => _bottom_right; set => _bottom_right = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2RECTANGLE lhs, G2RECTANGLE rhs)
            {
                return lhs._left_top == rhs._left_top && lhs._bottom_right == rhs._bottom_right;
            }
            public static bool operator !=(G2RECTANGLE lhs, G2RECTANGLE rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2RECTANGLEF32 : IEquatable<G2RECTANGLEF32>
        {
            public G2RECTANGLEF32(float x1, float y1, float x2, float y2)
            {
                _base = new BASE(SHAPE_RECTANGLEF32);
                _left_top = new G2POINTF32(x1, y1);
                _bottom_right = new G2POINTF32(x2, y2);
            }
            public G2RECTANGLEF32(G2POINTF32 lt, G2POINTF32 br) : this(lt._x, lt._y, br._x, br._y) { }
            public static G2RECTANGLEF32 create() => new G2RECTANGLEF32(G2POINTF32.create(), G2POINTF32.create());
            public void set(G2POINTF32 lt, G2POINTF32 br)
            {
                _left_top = lt;
                _bottom_right = br;
            }

            public void offset_by(G2POINTF32 point)
            {
                _left_top.offset_by(point);
                _bottom_right.offset_by(point);
            }

            public g2polygon_f32 make_polygon()
            {
                var res = new g2polygon_f32();
                res.add_point(_left_top);
                res.add_point(new G2POINTF32(_left_top.x, _bottom_right.y));
                res.add_point(_bottom_right);
                res.add_point(new G2POINTF32(_bottom_right.x, _left_top.y));
                return res;
            }
            #region overrides
            public bool Equals(G2RECTANGLEF32 other) => this == other;
            public override bool Equals(object obj) => Equals((G2RECTANGLEF32)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides
            #region props
            public G2POINTF32 left_top { get => _left_top; set => _left_top = value; }
            public G2POINTF32 bottom_right { get => _bottom_right; set => _bottom_right = value; }
            #endregion  // props
            #region operators
            public static bool operator ==(G2RECTANGLEF32 lhs, G2RECTANGLEF32 rhs)
            {
                return lhs._left_top == rhs._left_top && lhs._bottom_right == rhs._bottom_right; ;
            }
            public static bool operator !=(G2RECTANGLEF32 lhs, G2RECTANGLEF32 rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public partial struct G2POLYGON
        {
            public G2POLYGON(IntPtr ptr, uint len)
            {
                _base = new BASE(SHAPE_POLYGON);
                _ptr = ptr;
                _len = len;
            }
            public static G2POLYGON create() => new G2POLYGON(IntPtr.Zero, 0);
        }

        public partial struct G2POLYGONF32
        {
            public G2POLYGONF32(IntPtr ptr, uint len)
            {
                _base = new BASE(SHAPE_POLYGONF32);
                _ptr = ptr;
                _len = len;
            }
            public static G2POLYGONF32 create() => new G2POLYGONF32(IntPtr.Zero, 0);
        }
    }

    public class g2polygon : IEquatable<g2polygon>
    {
        public struct to_buf
        {
            public IntPtr points_ptr;
            public uint points_len;

            public to_buf(IntPtr ptr, uint len)
            {
                points_ptr = ptr;
                points_len = len;
            }
            public static to_buf create() => new to_buf(IntPtr.Zero, 0);
            public void free()
            {
                if (points_ptr != IntPtr.Zero && points_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(points_ptr);
                    if (gc_handle.IsAllocated) gc_handle.Free();
                    points_ptr = IntPtr.Zero;
                    points_len = 0;
                }
            }
        }
        public g2polygon() { }
        public g2polygon(ref G2SHAPE.G2POLYGON r) => from(ref r);
        public void from(ref G2SHAPE.G2POLYGON r)
        {
            var ptr = r._ptr;
            var len = r._len;
            if (_points != null)
            {
                _points.Clear();
                if (ptr != IntPtr.Zero && len > 0)
                {
                    var sz = Marshal.SizeOf(typeof(G2SHAPE.G2POINT));
                    for (int idx = 0; idx < len; ++idx)
                    {
                        var pt = (G2SHAPE.G2POINT)Marshal.PtrToStructure(ptr + idx * sz, typeof(G2SHAPE.G2POINT));
                        _points.Add(pt);
                    }
                }
            }
        }
        public void to(ref G2SHAPE.G2POLYGON l, ref to_buf buf)
        {
            l._base = new G2SHAPE.BASE(G2SHAPE.SHAPE_POLYGON);
            l._len = buf.points_len = (uint)(_points?.Count ?? 0);
            if (l._len > 0)
            {
                var len = (uint)l._len;
                var sz = Marshal.SizeOf(typeof(G2SHAPE.G2POINT));
                var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                if (gc_handle.IsAllocated)
                {
                    var ptr = gc_handle.AddrOfPinnedObject();
                    for (int idx = 0; idx < len; ++idx)
                    {
                        var pt = _points[idx];
                        Marshal.StructureToPtr(pt, ptr + idx * sz, false);
                    }
                    l._ptr = buf.points_ptr = ptr;
                }
            }
            else
            {
                l._ptr = IntPtr.Zero;
            }
        }
        public List<G2SHAPE.G2POINT> points() => _points;
        public void set_points(List<G2SHAPE.G2POINT> points) => _points = points;
        public void add_point(G2SHAPE.G2POINT point) => _points.Add(point);
        public void add_point(int x, int y) => _points.Add(new G2SHAPE.G2POINT(x, y));
        public void clear_points() => _points.Clear();
        public void remove_last_point()
        {
            var count = _points.Count;
            if (count > 0)
            {
                _points.RemoveAt(count - 1);
            }
        }
        public G2SHAPE.G2POINT centroid_point()
        {
            var centerX = 0F;
            var centerY = 0F;
            var area = 0F;
            var first_index = 0;
            int count = _points.Count;
            for (; first_index < count; ++first_index)
            {
                var second_index = (first_index + 1) % count;
                var first_point = _points[first_index];
                var second_point = _points[second_index];
                var factor_ = (float)((first_point.x * second_point.y) - (second_point.x * first_point.y));
                area += factor_;
                centerX += (first_point.x + second_point.x) * factor_;
                centerY += (first_point.y + second_point.y) * factor_;
            }
            area /= 2F;
            area *= 6F;
            var factor = 1F / area;
            centerX *= factor;
            centerY *= factor;
            return new G2SHAPE.G2POINT((int)centerX, (int)centerY);
        }
        #region overrides
        public bool Equals(g2polygon other) => this == other;
        public override bool Equals(object obj) => Equals((g2polygon)obj);
        public override int GetHashCode() => base.GetHashCode();
        #endregion  // overrides
        #region props
        public G2SHAPE.G2POINT centroid => centroid_point();
        #endregion  // props
        #region operators
        public static bool operator ==(g2polygon lhs, g2polygon rhs)
        {
            var res = lhs._points.Count == rhs._points.Count;
            if (res)
            {
                for (int idx = 0; idx < lhs._points.Count; ++idx)
                {
                    if (lhs._points[idx] != rhs._points[idx])
                    {
                        res = false;
                        break;
                    }
                }
            }
            return res;
        }
        public static bool operator !=(g2polygon lhs, g2polygon rhs) => !(lhs == rhs);
        #endregion  // operators
        private List<G2SHAPE.G2POINT> _points = new List<G2SHAPE.G2POINT>();
    }

    public class g2polygon_f32 : IEquatable<g2polygon_f32>
    {
        public struct to_buf
        {
            public IntPtr points_ptr;
            public uint points_len;

            public to_buf(IntPtr ptr, uint len)
            {
                points_ptr = ptr;
                points_len = len;
            }
            public static to_buf create() => new to_buf(IntPtr.Zero, 0);
            public void free()
            {
                if (points_ptr != IntPtr.Zero && points_len > 0)
                {
                    var gc_handle = GCHandle.FromIntPtr(points_ptr);
                    if (gc_handle.IsAllocated) gc_handle.Free();
                    points_ptr = IntPtr.Zero;
                    points_len = 0;
                }
            }
        }
        public g2polygon_f32() { }
        public g2polygon_f32(ref G2SHAPE.G2POLYGONF32 r) => from(ref r);
        public void from(ref G2SHAPE.G2POLYGONF32 r)
        {
            var ptr = r._ptr;
            var len = r._len;
            if (_points != null)
            {
                _points.Clear();
                if (ptr != IntPtr.Zero && len > 0)
                {
                    var sz = Marshal.SizeOf(typeof(G2SHAPE.G2POINTF32));
                    for (int idx = 0; idx < len; ++idx)
                    {
                        var pt = (G2SHAPE.G2POINTF32)Marshal.PtrToStructure(ptr + idx * sz, typeof(G2SHAPE.G2POINTF32));
                        _points.Add(pt);
                    }
                }
            }
        }
        public void to(ref G2SHAPE.G2POLYGONF32 l, ref to_buf buf)
        {
            l._base = new G2SHAPE.BASE(G2SHAPE.SHAPE_POLYGONF32);
            l._len = buf.points_len = (uint)(_points?.Count ?? 0);
            if (l._len > 0)
            {
                var len = (uint)l._len;
                var sz = Marshal.SizeOf(typeof(G2SHAPE.G2POINTF32));
                var gc_handle = GCHandle.Alloc(new byte[len * sz], GCHandleType.Pinned);
                if (gc_handle.IsAllocated)
                {
                    var ptr = gc_handle.AddrOfPinnedObject();
                    for (int idx = 0; idx < len; ++idx)
                    {
                        var pt = _points[idx];
                        Marshal.StructureToPtr(pt, ptr + idx * sz, false);
                    }
                    l._ptr = buf.points_ptr = ptr;
                }
            }
            else
            {
                l._ptr = IntPtr.Zero;
            }
        }
        public List<G2SHAPE.G2POINTF32> points() => _points;
        public void set_points(List<G2SHAPE.G2POINTF32> points) => _points = points;
        public void add_point(G2SHAPE.G2POINTF32 point) => _points.Add(point);
        public void add_point(float x, float y) => _points.Add(new G2SHAPE.G2POINTF32(x, y));
        public void clear_points() => _points.Clear();
        public void remove_last_point()
        {
            var count = _points.Count;
            if (count > 0)
            {
                _points.RemoveAt(count - 1);
            }
        }
        public G2SHAPE.G2POINTF32 centroid_point()
        {
            var centerX = 0F;
            var centerY = 0F;
            var area = 0F;
            var first_index = 0;
            int count = _points.Count;
            for (; first_index < count; ++first_index)
            {
                var second_index = (first_index + 1) % count;
                var first_point = _points[first_index];
                var second_point = _points[second_index];
                var factor_ = (float)((first_point.x * second_point.y) - (second_point.x * first_point.y));
                area += factor_;
                centerX += (first_point.x + second_point.x) * factor_;
                centerY += (first_point.y + second_point.y) * factor_;
            }
            area /= 2F;
            area *= 6F;
            var factor = 1F / area;
            centerX *= factor;
            centerY *= factor;
            return new G2SHAPE.G2POINTF32(centerX, centerY);
        }
        #region overrides
        public bool Equals(g2polygon_f32 other) => this == other;
        public override bool Equals(object obj) => Equals((g2polygon_f32)obj);
        public override int GetHashCode() => base.GetHashCode();
        #endregion  // overrides

        #region props
        public G2SHAPE.G2POINTF32 centroid => centroid_point();
        #endregion  // props

        #region operators
        public static bool operator ==(g2polygon_f32 lhs, g2polygon_f32 rhs)
        {
            var res = lhs._points.Count == rhs._points.Count;
            if (res)
            {
                for (int idx = 0; idx < lhs._points.Count; ++idx)
                {
                    if (lhs._points[idx] != rhs._points[idx])
                    {
                        res = false;
                        break;
                    }
                }
            }
            return res;
        }
        public static bool operator !=(g2polygon_f32 lhs, g2polygon_f32 rhs) => !(lhs == rhs);
        #endregion  // operators
        private List<G2SHAPE.G2POINTF32> _points = new List<G2SHAPE.G2POINTF32>();
    }
}
