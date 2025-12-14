using System;

namespace GDK
{
    public partial struct G2COLOR
    {
        public partial struct G2RGB_COLOR : IEquatable<G2RGB_COLOR>
        {
            public G2RGB_COLOR(byte red, byte green, byte blue, byte alpha = 255)
            {
                _red = red;
                _green = green;
                _blue = blue;
                _alpha = alpha;
            }

            public G2RGB_COLOR(ref G2RGB_COLOR r)
            {
                _red = r._red;
                _green = r._green;
                _blue = r._blue;
                _alpha = r._alpha;
            }

            public static G2RGB_COLOR create() => new G2RGB_COLOR(0, 0, 0);

            public void from(ref G2RGB_COLOR r)
            {
                _red = r._red;
                _green = r._green;
                _blue = r._blue;
                _alpha = r._alpha;
            }

            public void to(ref G2RGB_COLOR l)
            {
                l._red = _red;
                l._green = _green;
                l._blue = _blue;
                l._alpha = _alpha;
            }

            #region overrides
            public bool Equals(G2RGB_COLOR other) => this == other;
            public override bool Equals(object obj) => Equals((G2RGB_COLOR)obj);
            public override int GetHashCode() => base.GetHashCode();
            #endregion  // overrides

            #region props
            public byte red { get => _red; set => _red = value; }
            public byte green { get => _green; set => _green = value; }
            public byte blue { get => _blue; set => _blue = value; }
            public byte alpha { get => _alpha; set => _alpha = value; }
            #endregion  // props

            #region operators
            public static bool operator ==(G2RGB_COLOR lhs, G2RGB_COLOR rhs)
            {
                return lhs.red == rhs.red &&
                       lhs.green == rhs.green &&
                       lhs.blue == rhs.blue &&
                       lhs.alpha == rhs.alpha;
            }
            public static bool operator !=(G2RGB_COLOR lhs, G2RGB_COLOR rhs) => !(lhs == rhs);
            #endregion  // operators
        }

        public static ushort to_enum_color(G2RGB_COLOR color)
        {
            return g2foundation.g2_ivobject_rgb_color_to_enum_color(ref color);
        }

        public static G2RGB_COLOR to_rgb_color(ushort color)
        {
            var param = default(G2COLOR.G2RGB_COLOR);
            g2foundation.g2_ivobject_enum_color_to_rgb_color(ref param, color);
            return param;
        }
    }
}
