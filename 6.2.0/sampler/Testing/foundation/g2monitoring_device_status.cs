using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Linq;

namespace GDK
{
    public class g2monitoring_device_status
    {
        public static readonly byte NOT_SUPPORT = 100;
        public static readonly byte NOT_VALUE = 101;

        public enum CONST
        {
            NUM_UNITS_MAX = 64,
        }
        public enum SESSION
        {
            STARTING = 0,
            DISCONNECTED = 1,
            CONNECTING,
            CONNECTED,
            DISCONNECTING
        }
        public enum ONOFF
        {
            OFF = 0,
            ON
        }
        public enum CHECK_SYSTEM
        {
            ABNORMAL = 0,
            NORMAL = 1,
            NOT_USE = 2,
            NOT_SUPPORT = 100
        }
        public enum CHECK_EVENT
        {
            NO_EVENT = 0,
            EVENT = 1,
            NOT_USE = 2,
            NOT_SUPPORT = 100
        }
        public enum RECORD_MODE : uint
        {
            ALL = 4294967295,
            NONE = 0,
            RECORDING = 1,
            PLAYBACK = 2,
            ARCHIVE = 4,
            CLIPCOPY = 8,
            PANIC_RECORDING = 16,
            PANIC_NOT_USE = 32
        }
        public class RecordStatus
        {
            public RecordStatus(ref G2MONITORING_DEVICE_STATUS.RECORD_TYPE r)
            {
                _mode = r._mode;
                _begin = r._begin;
                _end = r._end;
                _on = new FNsOnType(ref r._on);
            }
            public RecordStatus()
            {
                _mode = (uint)RECORD_MODE.NONE;
                _on.reset();
            }
            public class FNsOnType
            {
                public FNsOnType(ref G2MONITORING_DEVICE_STATUS.RECORD_TYPE.ON_TYPE on)
                {
                    _record = on._record;
                    _panic = on._panic;
                    _archive = on._archive;
                    _clip = on._clip;
                    _play = on._play;
                }
                public void reset()
                {
                    _record = NOT_SUPPORT;
                    _panic = NOT_SUPPORT;
                    _archive = NOT_SUPPORT;
                    _clip = NOT_SUPPORT;
                    _play = NOT_SUPPORT;
                }
                public byte _record;
                public byte _panic;
                public byte _archive;
                public byte _clip;
                public byte _play;
            }

            public uint _mode;
            public G2TIME _begin;
            public G2TIME _end;
            public FNsOnType _on;

            public bool on_record { get { return _on._record == (byte)ONOFF.ON; } }
            public bool on_panic { get { return _on._panic == (byte)ONOFF.ON; } }
            public bool on_archive { get { return _on._archive == (byte)ONOFF.ON; } }
            public bool on_clip { get { return _on._clip == (byte)ONOFF.ON; } }
            public bool on_play { get { return _on._play == (byte)ONOFF.ON; } }
        }
        public class DiskStatus
        {
            public class Smart
            {
                public Smart(ref G2MONITORING_DEVICE_STORAGE_STATUS.SMART_TYPE smart)
                {
                    _status = smart._status;
                }
                public Smart()
                {
                    _status = (sbyte)STATUS.STATUS_UNSUPPORTED;
                }
                public sbyte _status;
            };
            public class TemperatureInfo
            {
                public enum TemperatureUnit
                {
                    UNIT_CELSIUS = 0,
                    UNIT_FAHRENHEIT
                };
                public TemperatureInfo(ref G2MONITORING_DEVICE_STORAGE_STATUS.TEMPERATURE_TYPE temp)
                {
                    _status = temp._status;
                    _unit = temp._unit;
                    _temperature = temp._temperature;
                }
                public TemperatureInfo()
                {
                    _status = (sbyte)STATUS.STATUS_DISABLED;
                    _unit = (sbyte)TemperatureUnit.UNIT_CELSIUS;
                    _temperature = 0.0f;
                }
                public sbyte _status;
                public sbyte _unit;
                public float _temperature;
            };
            public enum STATUS
            {
                STATUS_DISABLED = -2,
                STATUS_UNSUPPORTED = -1,
                STATUS_BAD = 0,
                STATUS_GOOD
            };
            public enum HDD_USAGE
            {
                HDD_USAGE_NONE = 0,
                HDD_USAGE_NOT_FORMATTED,
                HDD_USAGE_NOT_USING,
                HDD_USAGE_RECORD,
                HDD_USAGE_ARCHIVE,
                HDD_USAGE_CLIP_COPY,
                HDD_USAGE_EXTERNAL,
                HDD_USAGE_OTHER,
            };
            public enum RAID_LEVEL
            {
                RAID_LEVEL_NONE = 0,
                RAID_LEVEL_0,
                RAID_LEVEL_1,
                RAID_LEVEL_2,
                RAID_LEVEL_3,
                RAID_LEVEL_4,
                RAID_LEVEL_5,
                RAID_LEVEL_6,
                RAID_LEVEL_0_1,
                RAID_LEVEL_1_0,
            };
            public enum RAID_STATUS
            {
                RAID_STATUS_NORMAL = 0,
                RAID_STATUS_BROKEN,
                RAID_STATUS_DEGRADE,
                RAID_STATUS_BROKEN_DEGRADE,
                RAID_STATUS_PAIR_DEGRADE,
                RAID_STATUS_BROKEN_DOUBLE,
                RAID_STATUS_INIT_FAIL,
                RAID_STATUS_ABNORMAL,
                RAID_STATUS_REBUILDING,
                RAID_STATUS_WAIT_REBUILDING,
                RAID_STATUS_DEST_DEGRADE,
            };
            public enum DISK_TYPE
            {
                DISK_TYPE_UNKNOWN = 0,
                DISK_TYPE_IDE_HDD,
                DISK_TYPE_SCSI_HDD,
                DISK_TYPE_USB_HDD,
                DISK_TYPE_IDE_CDRW,
                DISK_TYPE_IDE_DVDRW,
                DISK_TYPE_SW_RAID_DISK,
                DISK_TYPE_FLASH_MEMORY,
                DISK_TYPE_ESATA_HDD,
                DISK_TYPE_ISCSI_HDD,
                DISK_TYPE_CAMERA_SD_CARD,
                DISK_TYPE_SMB_HDD,
            };
            public DiskStatus(ref G2MONITORING_DEVICE_STORAGE_STATUS storage)
            {
                _id = storage._id;
                _type = storage._type;
                _status = storage._status;
                _usage = storage._usage;
                _raid_level = storage._raid_level;
                _raid_status = storage._raid_status;
                _description = storage._description;
                _smart = new Smart(ref storage._smart);
                _temperature = new TemperatureInfo(ref storage._temperature);
            }
            public DiskStatus()
            {
                _id = -1;
                _type = (sbyte)DISK_TYPE.DISK_TYPE_UNKNOWN;
                _status = (sbyte)STATUS.STATUS_UNSUPPORTED;
                _usage = (sbyte)HDD_USAGE.HDD_USAGE_NONE;
                _raid_level = (sbyte)RAID_LEVEL.RAID_LEVEL_NONE;
                _raid_status = (sbyte)RAID_STATUS.RAID_STATUS_NORMAL;
            }
            public short _id;
            public sbyte _type;
            public sbyte _status;
            public sbyte _usage;
            public sbyte _raid_level;
            public sbyte _raid_status;
            public string _description;
            public Smart _smart;
            public TemperatureInfo _temperature;
        };
        public class Health
        {
            public Health(ref G2MONITORING_DEVICE_STATUS.HEALTH_TYPE health)
            {
                _record = health._record;
                _cameras = health._cameras.ToList();
                _cameras_record = health._cameras_record.ToList();
                _sensors = health._sensors.ToList();
                _textins = health._textins.ToList();
                _fans = health._fans.ToList();
                _storage = new List<DiskStatus>();
                for (int i = 0, size = (int)health._storage._len; i < size; ++i)
                {
                    IntPtr ptr = new IntPtr(health._storage._bunch.ToInt64() + i * Marshal.SizeOf(typeof(G2MONITORING_DEVICE_STORAGE_STATUS)));
                    G2MONITORING_DEVICE_STORAGE_STATUS s = (G2MONITORING_DEVICE_STORAGE_STATUS)Marshal.PtrToStructure(ptr, typeof(G2MONITORING_DEVICE_STORAGE_STATUS));
                    _storage.Add(new DiskStatus(ref s));
                }
            }
            public long _record;
            public List<byte> _cameras;
            public List<byte> _cameras_record;
            public List<byte> _sensors;
            public List<byte> _textins;
            public List<byte> _fans;
            public List<DiskStatus> _storage;
        }

        public G2GUID _site;
        public G2GUID _admin;
        public string _version;
        public int _connection;
        public uint _reason_disconnect;
        public int _authority;
        public bool _support_remote_panic_recording;
        public bool _valid;
        public G2MAC_ADDRESS _mac;
        public RecordStatus _record;
        public Health _health;
        public List<byte> _motion;
        public List<byte> _alarm_in;
        public List<byte> _alarm_out;
        public List<byte> _alarm_in_network;
        public List<byte> _text_in;
        public List<byte> _object;
        public List<byte> _video_blind;
        public List<byte> _video_analysis;
        public List<byte> _audio_in;
        public List<byte> _trip_zone;
        public List<byte> _tamper;
        public List<byte> _face_detect;
        public List<byte> _instant_record;

        public g2monitoring_device_status() { }
        public g2monitoring_device_status(ref G2MONITORING_DEVICE_STATUS status)
        {
            _site = status._site;
            _admin = status._admin;
            _version = status._version;
            _connection = status._connection;
            _reason_disconnect = status._reason_disconnect;
            _authority = status._authority;
            _support_remote_panic_recording = status._support_remote_panic_recording;
            _valid = status._valid;
            _mac = status._mac;
            _record = new RecordStatus(ref status._record);
            _health = new Health(ref status._health);
            _motion = status._motion.ToList();
            _alarm_in = status._alarm_in.ToList();
            _alarm_out = status._alarm_out.ToList();
            _alarm_in_network = status._alarm_in_network.ToList();
            _text_in = status._text_in.ToList();
            _object = status._object.ToList();
            _video_blind = status._video_blind.ToList();
            _video_analysis = status._video_analysis.ToList();
            _audio_in = status._audio_in.ToList();
            _trip_zone = status._trip_zone.ToList();
            _tamper = status._tamper.ToList();
            _face_detect = status._face_detect.ToList();
            _instant_record = status._instant_record.ToList();
        }
        public bool is_authority(G2RAS_AUTHORITY.TYPE authority) { return (_authority & (int)authority) != 0; }
        public bool is_panic_record_not_use() { return (_record._mode & (uint)RECORD_MODE.PANIC_NOT_USE) != 0; }
        public bool is_panic_recording() { return (_record._mode & (uint)RECORD_MODE.PANIC_RECORDING) != 0; }
        public static bool is_empty_status(List<byte> state) { return (state == null || state.Count == 0 || state[0] == NOT_VALUE); }
        public static int length_of_status(byte[] state)
        {
            int res = 0;
            if (state != null) foreach (byte val in state) if (val == NOT_VALUE) break; else res = res + 1;
            return res;
        }
    }
}
