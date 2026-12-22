"""Bind retail static-mesh fade observations to PE ranges, without execution."""
import hashlib
import json
from pathlib import Path
import struct
from prologue_code_anchors import Pe


def main():
    root = Path(__file__).resolve().parents[1]
    pe = Pe(root / '../Fable.exe')
    if pe.identity['sha256'] != '41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10':
        raise ValueError('Unexpected executable for these observations')
    multiplier = struct.unpack('<f', pe.read(0x1231724, 4))[0]
    if multiplier != struct.unpack('<f', struct.pack('<f', 1 / 255))[0]:
        raise ValueError('Draw alpha normalization differs')
    ranges = [(0xba1737,0xba177a,'normal primitive material/fade flags'),
              (0xba23d9,0xba258d,'draw-alpha shader constant preparation'),
              (0xba5870,0xba5890,'alpha-reference scaling observation window')]
    code = [{'start':hex(a),'end':hex(b),'role':role,
             'sha256':hashlib.sha256(pe.read(a,b-a)).hexdigest()} for a,b,role in ranges]
    entries = struct.unpack('<8I', pe.read(0xba48a8,32))
    switches = []
    for mode, address in enumerate(entries, 1):
        if not 0xba2600 <= address < 0xba48a8:
            raise ValueError('Unexpected shader mode target')
        switches.append({'mode':mode,'address':hex(address),
                         'prefix_32_sha256':hashlib.sha256(pe.read(address,32)).hexdigest()})
    result = {'schema':1,'status':'pass','executable_sha256':pe.identity['sha256'],
              'normalization':{'address':'0x01231724','float32':multiplier},
              'code_ranges':code,'first_eight_shader_switch_targets':switches,
              'observations':[
                  '0xba1737 reads material Transparent/BooleanAlpha and runtime primitive flags.',
                  'For drawAlpha < 255, original adds 5 when runtime primitive mask 0x200 is clear; otherwise adds 10.',
                  'BooleanAlpha then adds mask 2. Without BooleanAlpha, Transparent adds mask 5.',
                  'Normal static draw interprets mask 1 as blend on and depth write off.',
                  'Shader preparation reads draw-record alpha byte +8 and normalizes with float32(1/255).',
                  'The normalized alpha reaches shader constant +0x2c or fixed-function texture factor.',
                  'Draw reference uses integer (drawAlpha * objectAlphaRef) >> 8.'
              ],'limitations':[
                  'Static analysis, not original renderer execution or Android fade acceptance.',
                  'First eight switch targets are address anchors, not decoded shader semantics.',
                  'Diffuse alpha-combine operation and exact per-mode selection remain to be proven.',
                  'Special primitive mask 0x200 and render passes are not equivalent to ordinary blending.'
              ]}
    out = root / 'docs/evidence/week-017-material-fade-policy.json'
    out.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    print('PASS: retail identity, alpha normalization and 8 shader-mode anchors; fade implementation still open')


if __name__ == '__main__':
    main()
