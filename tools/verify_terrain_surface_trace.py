"""Require exact reference/model words and both x87 precision configurations."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys

def main():
    root = Path(sys.argv[1])
    counts = Counter()
    outcomes = Counter()
    rows = (root / 'windows.tsv').read_text().splitlines()
    assert len(rows) == 8192, len(rows)
    for index, row in enumerate(rows):
        words = list(map(int, row.split()))
        assert len(words) == 32, (index, len(words))
        assert words[:2] == [index // 2, [53, 64][index % 2]]
        assert words[2:17] == words[17:], (index, words)
        counts[words[1]] += 1
        actual = words[2:17]
        outcomes['hit' if actual[6] else 'clear'] += 1
        outcomes['roots_'+str(actual[7])] += 1
        if actual[7] == 1:
            assert actual[6] == 1 and actual[12] == 1
        if not actual[6]:
            # Authored output sentinels must survive clear results.
            import struct
            assert actual[:6] == [struct.unpack('<I', struct.pack('<f', x))[0] for x in range(101,107)]
    assert outcomes['hit'] and outcomes['clear'] and outcomes['roots_1'] and outcomes['roots_2']
    report = dict(cases=4096, observations=len(rows), compared_words=len(rows)*15,
                  exact=True, precision_counts=dict(counts), outcomes=dict(outcomes),
                  input_sha256=hashlib.sha256((root/'oracle-inputs.tsv').read_bytes()).hexdigest(),
                  scope='Whole original 874F40/874F80/875550/8751D0; authored provider/validation/normal boundaries. No production Android binding or retail extra-height provider acceptance.')
    (root/'report.json').write_text(json.dumps(report, indent=2)+'\n', encoding='utf-8')
    print(json.dumps(report))

if __name__ == '__main__':
    main()
