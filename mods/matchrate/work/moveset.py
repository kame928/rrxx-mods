from pathlib import Path
import re,shutil,subprocess
w=Path('work');d=Path('C:/rrxx/rrxx-recomp/build/dev-release-opt')
dest=d/'moveset';dest.mkdir(exist_ok=True)
for f in ['rexruntime.dll','rexgpu-xenos.dll','rrxx.toml']:shutil.copy2(d/'randomstart'/f,dest/f)
new=d/'movesetbuild';new.mkdir(exist_ok=True)
for f in (d/'randomstartbuild').iterdir():
 if f.suffix not in ('.cpp','.h'):continue
 s=f.read_text()
 if f.name in [f'rrxx_recomp.{i}.cpp' for i in [19,22,55,38]]:
  s='#include "moveset.h"\n'+s
  tick='REX_LOAD_U32(0x8271fd0c)'
  if f.name.endswith('.38.cpp'):
   s=s.replace('edge::track(',f'repertoire::observe(a,{tick},REX_LOAD_U32(a+184),REX_LOAD_U32(a+192));edge::track(')
  elif f.name.endswith('.19.cpp'):
   s=s.replace('if(promoted==old&&ctx.r7.u32!=old)',f'if(promoted==old)ctx.r7.u64=repertoire::pick(fighter,{tick},ctx.r7.u32,n,col,rows,false);\n   if(promoted==old&&ctx.r7.u32!=old)')
   s=s.replace('if(old!=chosen) REX_STORE_U16',f'repertoire::commit(REX_LOAD_U32(owner+16),{tick},chosen);\n     if(old!=chosen) REX_STORE_U16')
  else:
   s,n=re.subn(r'rr_variety\((ctx.r\d+.u32),before,n,(ctx.r\d+.u32),rows,rr_elapsed\(\)\)',rf'repertoire::pick(REX_LOAD_U32(\1+16),{tick},before,n,\2,rows,true)',s)
   assert n==1
  (w/('moveset'+f.name)).write_text(s)
 (new/f.name).write_text(s)
shutil.copy2(w/'moveset.h',new/'moveset.h')
shutil.copy2(w/'strictedge.h',new/'strictedge.h')
s=(d/'randomstartbuild.ninja').read_text().replace('randomstartbuild','movesetbuild').replace('randomstart/rrxx-randomstart.exe','moveset/rrxx-moveset.exe')
(d/'movesetbuild.ninja').write_text(s)
subprocess.run(['ninja','-C',str(d),'-f','movesetbuild.ninja','moveset/rrxx-moveset.exe','-j','5'],check=True)
out=Path('outputs')
(out/'RRXX-JP-moveset.cmd').write_text((out/'RRXX-JP-randomstart.cmd').read_text().replace('randomstart','moveset'))
