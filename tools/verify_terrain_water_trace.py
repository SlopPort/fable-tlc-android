"""Compare numeric values and exact resource acquire/destruction protocol."""
from collections import Counter
import hashlib
import json
from pathlib import Path
import sys

def main():
    root=Path(sys.argv[1]);counts=Counter();maximum=0
    rows=(root/'windows.tsv').read_text().splitlines();assert len(rows)==8192
    for n,line in enumerate(rows):
        w=list(map(int,line.split()));assert len(w)==40
        assert w[:2]==[n//2,[53,64][n%2]]
        assert w[2:21]==w[21:],(n,w)
        a=w[2:21];counts['wet' if a[0] else 'dry']+=1
        counts['nonzero_average' if a[2] else 'zero_average']+=1
        counts['destructor_observed' if a[4] else 'no_destructor']+=1
        maximum=max(maximum,a[3])
    assert counts['wet'] and counts['dry'] and counts['nonzero_average'] and counts['zero_average'] and counts['destructor_observed']
    report=dict(status='pass',cases=4096,observations=8192,compared_words=8192*19,exact=True,
        outcomes=dict(counts),maximum_acquires=maximum,
        inputs_sha256=hashlib.sha256((root/'oracle-inputs.tsv').read_bytes()).hexdigest(),
        trace_sha256=hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),
        scope='Whole81FB00/81FCC0/81FEC0, original CRT; authored theme-resolution and destructor boundaries. Whole63A420 with authored world lookup/validation/transform bridges.')
    metadata=json.loads((root/'retail-probes.json').read_text());private=(root/'retail-windows.tsv').read_text().splitlines();assert len(private)==768
    hits=0
    for n,line in enumerate(private):
        w=list(map(int,line.split()));assert len(w)==40 and w[:2]==[n//2,[53,64][n%2]]
        assert w[2:21]==w[21:],(n,w)
        probe=metadata['probes'][n//2];value=w[20]
        if n%2==0:probe['height_bits']=value;hits+=value!=0
        else:assert probe['height_bits']==value
    assert hits>0
    (root/'retail-expected.json').write_text(json.dumps(metadata,indent=2)+'\n',encoding='utf-8')
    report.update(retail_cases=384,retail_observations=768,retail_nonzero=hits,retail_compared_words=768*19,retail_expected_sha256=hashlib.sha256((root/'retail-expected.json').read_bytes()).hexdigest())
    (root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print(json.dumps(report))

if __name__=='__main__':main()
