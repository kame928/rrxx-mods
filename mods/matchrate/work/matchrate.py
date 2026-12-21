from pathlib import Path
import subprocess as sp,shutil
w=Path('work')
r=Path('C:/rrxx/rrxx-recomp')
sdk=r/'build/sdk'
d=r/'build/dev-release-opt'
dest=d/'matchrate'
dest.mkdir(exist_ok=True)
for f in ['rrxx.toml','rexruntime.dll','rrxx-ropehair.exe']:shutil.copy2(d/'ropehair'/f,dest/f.replace('ropehair','matchrate'))
src=r/'third_party/rexglue-sdk/src/graphics/graphics_system.cpp'
s=src.read_text(encoding='utf8')
key='        while (vsync_worker_running_) {'
assert s.count(key)==1
s=s.replace('REXCVAR_DEFINE_STRING(swap_post_effect','#include "matchrate.h"\nREXCVAR_DEFINE_STRING(swap_post_effect',1)
s=s.replace(key,'''        matchrate::Speed speed;
        auto logRate=std::fopen("../../logs/matchrate.tsv","w");
        auto recordRate=[&](){
          if(logRate){std::fprintf(logRate,"%u %llu\\\\n",speed.percent(),speed.interval(vsync_interval_ticks));std::fflush(logRate);}
        };
        recordRate();
        while (vsync_worker_running_) {
          if(speed.change(matchrate::poll())){
            last_frame_time=chrono::Clock::QueryGuestTickCount();
            recordRate();
          }''').replace('? vsync_interval_ticks : no_vsync_interval_ticks','? speed.interval(vsync_interval_ticks) : no_vsync_interval_ticks').replace('        return 0;\n      }));','        if(logRate)std::fclose(logRate);\n        return 0;\n      }));',1)
(sdk/'matchrate.cpp').write_text(s.replace(r'\\n",speed.percent()',r'\n",speed.percent()'),encoding='utf8')
shutil.copy2(w/'matchrate.h',sdk)
commands=sp.check_output(['ninja','-f','build-Release.ninja','-t','commands','rexgpu-xenos'],cwd=sdk,text=True).splitlines()
obj='src/graphics/CMakeFiles/rexgpu-xenos.dir/Release/graphics_system.cpp.obj'
cc=next(c for c in commands if c.endswith(src.as_posix())).replace(src.as_posix(),'matchrate.cpp').replace(obj,'matchrate.obj').replace(obj.replace('/','\\'),'matchrate.obj')
link=commands[-1].replace(obj,'matchrate.obj').replace('src/graphics/CMakeFiles/rexgpu-xenos.dir/Release/d3d12/command_processor.cpp.obj','ropehair.obj').replace(str(r/'third_party/rexglue-sdk/out/win-amd64/Release/rexgpu-xenos'),str(dest/'rexgpu-xenos'))
assert 'ropehair.obj' in link and 'matchrate.obj' in link and str(dest/'rexgpu-xenos.dll') in link
for c in [cc+' -I'+src.parent.as_posix(),link]:sp.run(c,cwd=sdk,check=True)
out=Path('outputs')
(out/'RRXX-JP-matchrate.cmd').write_text((out/'RRXX-JP-ropehair.cmd').read_text().replace('ropehair','matchrate'))
