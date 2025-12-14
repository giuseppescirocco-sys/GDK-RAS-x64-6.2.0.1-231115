using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Text;
using SlimDX;
using SlimDX.DirectSound;
using SlimDX.Multimedia;

using GDK;

namespace GDK_tester
{
    public class SoundCapture
    {
        public struct SOUND_INFO
        {
            public static SOUND_INFO get(ref G2AUDIO_CODEC_INFO ci)
            {
                int outputSize = ci.segment * ci.channel * (ci.bits_per_sample / 8);
                return get(ci.sampling, (short)ci.bits_per_sample, (short)ci.channel, 2, outputSize);
            }
            public static SOUND_INFO get(int samplesPerSecond, short bitsPerSample, short channels, int duration, int bufferSize)
            {
                duration = Math.Max(duration, 1);

                short blockAlign = (short)(bitsPerSample * channels / 8);
                int averageBytesPerSecond = (samplesPerSecond * blockAlign);
                int bufferCount = ((averageBytesPerSecond / bufferSize) * duration);
                int bufferSizeDS = (bufferSize * bufferCount);

                SOUND_INFO si = new SOUND_INFO();
                si._samplesPerSecond = samplesPerSecond;
                si._bitsPerSample = bitsPerSample;
                si._channels = channels;
                si._blockAlign = blockAlign;
                si._averageBytesPerSecond = averageBytesPerSecond;
                si._duration = duration;
                si._bufferSize = bufferSize;
                si._bufferCount = bufferCount;
                si._bufferSizeDS = bufferSizeDS;
                return si;
            }
            public WaveFormat toWaveFormat()
            {
                WaveFormat waveFormat = new WaveFormat();
                waveFormat.FormatTag = WaveFormatTag.Pcm;
                waveFormat.SamplesPerSecond = samplesPerSecond;
                waveFormat.BitsPerSample = bitsPerSample;
                waveFormat.Channels = channels;
                waveFormat.BlockAlignment = blockAlign;
                waveFormat.AverageBytesPerSecond = averageBytesPerSecond;
                return waveFormat;
            }
            public CaptureBufferDescription toCaptureBufferDescription()
            {
                CaptureBufferDescription cbDesc = new CaptureBufferDescription();
                cbDesc.Format = toWaveFormat();
                cbDesc.BufferBytes = bufferSizeDS;
                cbDesc.WaveMapped = true;
                return cbDesc;
            }
            public int samplesPerSecond { get { return _samplesPerSecond; } }
            public short bitsPerSample { get { return _bitsPerSample; } }
            public short channels { get { return _channels; } }
            public short blockAlign { get { return _blockAlign; } }
            public int averageBytesPerSecond { get { return _averageBytesPerSecond; } }
            public int duration { get { return _duration; } }
            public int bufferSize { get { return _bufferSize; } }
            public int bufferCount { get { return _bufferCount; } }
            public int bufferSizeDS { get { return _bufferSizeDS; } }

            private int _samplesPerSecond;
            private short _bitsPerSample;
            private short _channels;
            private short _blockAlign;
            private int _averageBytesPerSecond;
            private int _duration;
            private int _bufferSize;
            private int _bufferCount;
            private int _bufferSizeDS;
        }
        public SoundCapture()
        {
            _devices = DirectSoundCapture.GetDevices();
            _capture = null;
            _buffer = null;
            _offsetNext = 0;
        }
        ~SoundCapture()
        {
            cleanup();
            _devices = null;
        }
        public bool startup(Guid guid, ref G2AUDIO_CODEC_INFO ci)
        {
            return startup(guid, SOUND_INFO.get(ref ci));
        }
        public bool startup(Guid guid, SOUND_INFO si)
        {
            try {
                lock (this) {
                    cleanup();
                    _capture = new DirectSoundCapture(guid);
                    _desc = si.toCaptureBufferDescription();
                    _buffer = new CaptureBuffer(_capture, _desc);
                    _data = new byte[si.bufferSize];
                    _si = si;
                    _offsetNext = 0;
                    _buffer.Start(true);
                    return Valid;
                }
            }
            catch (Exception ex) {
                Debug.WriteLine(ex.ToString());
            }
            cleanup();
            return false;
        }
        public void cleanup()
        {
            lock (this) {
                if (_buffer != null) {
                    if (_buffer.Capturing) {
                        _buffer.Stop();
                    }
                    _buffer.Dispose();
                    _buffer = null;
                }
                if (_capture != null) {
                    _capture.Dispose();
                    _capture = null;
                }
            }
        }
        public bool check(out byte[] data, out int size)
        {
            try {
                if (Capturing) {
                    lock (this) {
                        if (Capturing) {
                            int nextPos = _buffer.CurrentCapturePosition;
                            int readPos = _buffer.CurrentReadPosition;
                            int dataSize = ((readPos >= _offsetNext) ? (readPos - _offsetNext) : (readPos - _offsetNext + _si.bufferSizeDS));
                            int readSize = _si.bufferSize;
                            if (readSize > 0 && dataSize > readSize) {
                                _buffer.Read(_data, 0, readSize, _offsetNext);
                                _offsetNext = (_offsetNext + readSize) % _si.bufferSizeDS;
                                data = new byte[readSize];
                                Array.Copy(_data, data, readSize);
                                size = readSize;
                                return (data != null && size > 0);
                            }
                        }
                    }
                }
            }
            catch (Exception ex) {
                Debug.WriteLine(ex.ToString());
            }
            data = null;
            size = 0;
            return false;
        }

        public bool Valid { get { return _capture != null && _buffer != null && _data != null; } }
        public bool Capturing { get { return Valid && _buffer.Capturing; } }
        public DeviceCollection Devices { get { return _devices; } }
        public SOUND_INFO si { get { return _si; } }

        private DeviceCollection _devices;
        private DirectSoundCapture _capture;
        private CaptureBufferDescription _desc;
        private CaptureBuffer _buffer;
        private byte[] _data;
        private SOUND_INFO _si;
        private int _offsetNext;
    }
}
