from pathlib import Path
root=Path(__file__).resolve().parents[1]
p=root/'android/src/org/slopport/fable/WalkActivity.java'
s=p.read_text(encoding='utf-8')
old='save=new SaveSlot(new java.io.File(getExternalFilesDir(null),"save"),"slot0");'
new='save=new SaveSlot(getIntent().getBooleanExtra("save_restart_probe",false)?new java.io.File(getCacheDir(),"walk-save-restart-probe"):new java.io.File(getExternalFilesDir(null),"save"),"slot0");'
if old in s:p.write_text(s.replace(old,new),encoding='utf-8')
elif new not in s:raise RuntimeError('Save initialization changed')
