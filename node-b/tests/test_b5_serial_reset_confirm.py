# B5 联合采集测试：核验 C 板复位请求与后续串口横幅的确认条件。
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import b5_g3_joint as j

class SerialCompletion(unittest.TestCase):
    # 准备临时回执目录和预先批准的人工复位授权。
    def setUp(self):
        self.tmp=tempfile.TemporaryDirectory();self.addCleanup(self.tmp.cleanup);self.root=Path(self.tmp.name)
        self.auth=dict(reset_confirmation='SERIAL_DISARMED_AFTER_INTENT',owner_manual_reset_preapproved=True,operator_wait_extra_s=180)
    # 用给定的单调时钟值模拟收到横幅时的确认操作。
    def confirm(self,now):
        with patch.object(j.g,'maybe',side_effect=lambda p:json.loads(Path(p).read_text()) if Path(p).exists() else None),\
             patch.object(j.g,'save',side_effect=lambda p,v:Path(p).write_text(json.dumps(v))):
            j.confirm_serial_reset(self.root,self.auth,now)
    # 缺少复位请求记录时不能生成确认。
    def test_no_intent_no_automatic_confirmation(self):
        with self.assertRaisesRegex(ValueError,'WITHOUT_APPROVED_INTENT'):self.confirm(101)
    # 请求后的新横幅可生成回执，回执保留物理复位原因未证实的状态。
    def test_new_banner_after_intent_confirms_without_chat(self):
        (self.root/'RESET_REQUESTED.json').write_text(json.dumps({'monotonic':100}))
        self.confirm(200);r=json.loads((self.root/'C_RESET_OWNER_DONE.json').read_text())
        self.assertEqual(r['monotonic'],200);self.assertFalse(r['owner_chat_ack_required']);self.assertFalse(r['physical_reset_cause_proven'])
    # 请求前或超出操作时限的横幅均不能确认复位。
    def test_pre_intent_or_out_of_budget_stops(self):
        (self.root/'RESET_REQUESTED.json').write_text(json.dumps({'monotonic':100}))
        for t in (99,401):
            with self.assertRaisesRegex(ValueError,'WITHOUT_APPROVED_INTENT'):self.confirm(t)
    # 串口确认模式仍须显式批准人工复位。
    def test_explicit_owner_preapproval_required(self):
        (self.root/'RESET_REQUESTED.json').write_text(json.dumps({'monotonic':100}));self.auth['owner_manual_reset_preapproved']=False
        with self.assertRaisesRegex(ValueError,'WITHOUT_APPROVED_INTENT'):self.confirm(101)
    # 旧模式继续等待负责人确认，不自动生成完成回执。
    def test_legacy_mode_still_waits_for_owner_chat(self):
        self.auth={};self.confirm(101);self.assertFalse((self.root/'C_RESET_OWNER_DONE.json').exists())
    # 人工复位确认的启动时限仍为 30 秒。
    def test_thirty_second_start_gate_not_changed(self):
        self.assertEqual(j.g.CRITERIA['manual_reset_ack_max_s'],30)

if __name__=='__main__':unittest.main()
