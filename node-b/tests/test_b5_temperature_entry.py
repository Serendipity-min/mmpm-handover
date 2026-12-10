# B5 温度复核测试：用上报入口记录将云端读数对应到 B 板采集帧。
import unittest
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import b5_channel_review as r

class Entry(unittest.TestCase):
    # 构造同一读数的上报消息、入口时间和原始帧候选时间。
    def setUp(self):
        self.m=dict(seq=7,timestamp=100000,session_id='can-12-1',value=25.26)
        self.e=dict(seq=7,report_utc=100000,arrival_utc=101600,epoch=12,boot=1,centi=2526,valid=1,lost=0)
        self.frames=[dict(object_centi=2526,UTC_candidates=[101400])]
    # 用入口到达时间匹配帧，保留原始上报时间戳。
    def test_report_anchor_is_not_measurement_time(self):
        self.assertFalse(r.match_temperature(self.m,self.frames))
        self.assertTrue(r.match_temperature_entry(self.m,self.frames,self.e))
        self.assertEqual(self.m['timestamp'],100000)
    # 超过 2500 毫秒的候选帧不能匹配。
    def test_2500ms_age_not_relaxed(self):
        self.frames[0]['UTC_candidates']=[99099]
        self.assertFalse(r.match_temperature_entry(self.m,self.frames,self.e))
    # 候选帧晚于入口时间且超出允许的相位偏差时，匹配失败。
    def test_future_frame_beyond_original_phase_bound_rejected(self):
        self.frames[0]['UTC_candidates']=[101603]
        self.assertFalse(r.match_temperature_entry(self.m,self.frames,self.e))
    # 逐项核对序号、会话、温度、丢失和有效标志。
    def test_seq_session_value_loss_or_invalid_rejected(self):
        for changes in ({'seq':8},{'epoch':13},{'boot':2},{'centi':2527},{'lost':1},{'valid':0}):
            with self.assertRaises(ValueError):r.match_temperature_entry(self.m,self.frames,dict(self.e,**changes))
    # 缺少入口记录时，单凭云端消息不能通过复核。
    def test_missing_entry_is_not_filled_from_broker(self):
        with self.assertRaises(ValueError):r.match_temperature_entry(self.m,self.frames,None)

if __name__=='__main__':unittest.main()
