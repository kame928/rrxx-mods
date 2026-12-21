from pathlib import Path
import subprocess as sp,shutil
w=Path('work')
r=Path('C:/rrxx/rrxx-recomp')
sdk=r/'build/sdk'
d=r/'build/dev-release-opt'
dest=d/'ropehair'
dest.mkdir(exist_ok=True)
for f in ['rrxx.toml','rexruntime.dll','rrxx-shadowcam.exe']:shutil.copy2(d/'shadowcam'/f,dest/f.replace('shadowcam','ropehair'))
s=(sdk/'redvalley.cpp').read_text(encoding='utf8')
key='restore.active&&(edgeFlags&16)!=0'
assert s.count(key)==1
s=s.replace(key,'restore.active && ((edgeFlags & 16u) || index_count==417 || index_count==109)')
key='  if(depthRestore.change)rf[XE_GPU_REG_RB_DEPTHCONTROL]=depthRestore.saved&~4u;'
assert s.count(key)==1
s=s.replace(key,'''  // Transparent foreground ropes must not occlude subsequent alpha-tested hair.
  if(depthRestore.change){
    rf[XE_GPU_REG_RB_DEPTHCONTROL]=depthRestore.saved&~4u;
    if(index_count==417 || index_count==109){
      static auto traceHair=std::fopen("../../logs/ropehair.tsv","w");
      static unsigned samples=0;
      if(traceHair && samples++<32){
        std::fprintf(traceHair,"%u %x %x %x\\n",index_count,edgeFlags,depthRestore.saved,unsigned(rf[XE_GPU_REG_RB_DEPTHCONTROL]));
        std::fflush(traceHair);
      }
    }
  }''')
(sdk/'ropehair.cpp').write_text(s,encoding='utf8')
src=r/'third_party/rexglue-sdk/src/graphics/d3d12/command_processor.cpp'
recipe=(w/'cuehide.py').read_text().split('commands=sp.check_output')[1].split("for f in ['rexruntime.dll'")[0]
exec("commands=sp.check_output"+recipe.replace('cuehide','ropehair'))
out=Path('outputs')
(out/'RRXX-JP-ropehair.cmd').write_text((out/'RRXX-JP-shadowcam.cmd').read_text().replace('shadowcam','ropehair'))
