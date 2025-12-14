// SpinCircle.cs : class file
//
using System;
using System.Collections.Generic;
using System.Data;
using System.Drawing;
using System.Drawing.Drawing2D;

namespace textin_clip_saver
{
    using Graphics = System.Drawing.Graphics;

    /// <summary>
    /// @ GCX.Controls.SpinCircle
    /// </summary>
    internal class SpinCircle
    {
        private struct OptionType
        {
            private OptionType(float inner_radius, float outer_radius, float tickness, int count_spoke)
            {
                this.inner_radius = inner_radius;
                this.outer_radius = outer_radius;
                this.tickness = tickness;
                this.count_spoke = count_spoke;
            }
            public static OptionType factory()
            {
                return new OptionType(7.8F, 8.0F, 4.0F, 9);
            }

            public float inner_radius;
            public float outer_radius;
            public float tickness;
            public int count_spoke;
        }
        
        /// <summary>
        /// @ SpinCircle
        /// <para>&#160;&#160;constructor</para>
        /// </summary>
        public SpinCircle()
        {
            _option = OptionType.factory();
            _progress = 0;
        }

        /// <summary>
        /// @ create
        /// </summary>
        /// <param name="color">Color type</param>
        /// <param name="center">PointF type</param>
        /// <returns></returns>
        public bool create(Color color, PointF center)
        {
            this._progress = 0;
            this._color = color;
            this._center = center;
            this._colors = imp_gen_colors(_color, true, _option.count_spoke, _option.count_spoke);
            this._angles = imp_gen_angles(_option.count_spoke);
            this._created = (this._colors.Length >= _option.count_spoke &&
                             this._angles.Length >= _option.count_spoke);
            return this._created;
        }

        /// <summary>
        /// @ cleanup
        /// </summary>
        public void cleanup()
        {
            this._created = false;
            this._progress = 0;
            this._colors = null;
            this._angles = null;
        }

        /// <summary>
        /// @ render
        /// </summary>
        /// <param name="g">Graphics type</param>
        /// <returns>bool type</returns>
        public bool render(Graphics g)
        {
            if (_created)
            {
                SmoothingMode pre = g.SmoothingMode;
                g.SmoothingMode = SmoothingMode.HighQuality;
                int pos = _progress;
                for (int i = 0; i < _option.count_spoke; ++i, ++pos)
                {
                    pos = pos % _option.count_spoke;
                    imp_disp(g, imp_calc_coord(ref _center, _option.inner_radius, _angles[pos]),
                                imp_calc_coord(ref _center, _option.outer_radius, _angles[pos]),
                                _colors[i], _option.tickness);
                }
                g.SmoothingMode = pre;
                return true;
            }
            return false;
        }

        /// <summary>
        /// @ set_progress
        /// </summary>
        /// <param name="progress">int type</param>
        public void set_progress(int progress)
        {
            _progress %= _option.count_spoke;
        }

        /// <summary>
        /// @ update
        /// </summary>
        public void update()
        {
            _progress = ++_progress % _option.count_spoke;
        }

        private Color[] imp_gen_colors(Color _color, bool shade, int total, int count_spoke)
        {
            Color[] res = new Color[total];
            int inc = byte.MaxValue / count_spoke;
            int percent_darken = 0;

            for (int i = 0; i < total; ++i)
            {
                if (shade)
                {
                    if (i == 0 ||
                        i < total - count_spoke)
                    {
                        res[i] = _color;
                    }
                    else
                    {
                        percent_darken = Math.Min(percent_darken + inc, byte.MaxValue);
                        res[i] = imp_calc_darken(ref _color, percent_darken);
                    }
                }
                else
                {
                    res[i] = _color;
                }
            }
            return res;
        }
        private float[] imp_gen_angles(int count_spoke)
        {
            float[] res = new float[count_spoke];
            float a = 360.0F / count_spoke;
            for (int i = 0; i < count_spoke; ++i)
            {
                res[i] = (i == 0) ? a : res[i - 1] + a;
            }
            return res;
        }
        private Color imp_calc_darken(ref Color _color, int percent)
        {
            return Color.FromArgb(percent, _color);
        }
        private PointF imp_calc_coord(ref PointF _center, float radius, float angle)
        {
            double factor = Math.PI * angle / 180.0;
            return new PointF((float)(_center.X + radius * Math.Cos(factor)), (float)(_center.Y + radius * Math.Sin(factor)));
        }
        private void imp_disp(Graphics g, PointF start, PointF end, Color _color, float thickness)
        {
            SolidBrush br = new SolidBrush(_color);
            Pen pen = new Pen(new SolidBrush(_color), thickness);
            pen.SetLineCap(LineCap.Round, LineCap.Round, DashCap.Round);
            g.DrawLine(pen, start, end);
        }

        private OptionType _option;
        private bool _created;
        private int _progress;
        private Color _color;
        private PointF _center;
        private float[] _angles;
        private Color[] _colors;
    } // !_class_GCX.Controls.GCX.Controls.SpinCircle
} // !_namespace_GCX.Controls