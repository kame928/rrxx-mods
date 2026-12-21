from pathlib import Path
import subprocess as sp,shutil
w=Path(__file__).resolve().parent
r=Path('C:/rrxx/rrxx-recomp')
sdk=r/'build/sdk'
d=r/'build/dev-release-opt'
dest=d/'cuehide'
dest.mkdir(exist_ok=True)
src=r/'third_party/rexglue-sdk/src/graphics/d3d12/command_processor.cpp'
t=src.read_text()
t=t.replace('#include <algorithm>', '#include <algorithm>\n#include <atomic>\nstatic std::atomic<unsigned> frontPosts{};\nstatic std::atomic<bool> hideMatchHud{false};\nextern "C" __declspec(dllexport) void ToggleMatchHud(unsigned hide){hideMatchHud.store(hide!=0);}\nextern "C" __declspec(dllexport) void SetFrontPosts(unsigned mask){frontPosts.store(mask);}')
draw="""    deferred_command_list_.D3DDrawIndexedInstanced(
        primitive_processing_result.host_draw_vertex_count, 1, 0, 0, 0);"""
assert t.count(draw)==1
t=t.replace(draw,(w/'postdraw.inc').read_text()+draw)
key='  bool memexport_used_vertex = vertex_shader->memexport_eM_written() != 0;'
assert t.count(key)==1
t=t.replace(key,key+'\n'+(w/'cuehide.inc').read_text())
mark='  bool surface_pitch_is_zero = regs.Get<reg::RB_SURFACE_INFO>().surface_pitch == 0;'
assert t.count(mark)==1
(sdk/'cuehide.cpp').write_text(t.replace(mark,r'''
  auto &rf=*register_file_;
  struct Restore {
    RegisterFile& r; unsigned b,red,green,blue,alpha; bool active=false;
    ~Restore(){ if(active){
      r[XE_GPU_REG_RB_BLENDCONTROL0]=b;
      r[XE_GPU_REG_RB_BLEND_RED]=red;
      r[XE_GPU_REG_RB_BLEND_GREEN]=green;
      r[XE_GPU_REG_RB_BLEND_BLUE]=blue;
      r[XE_GPU_REG_RB_BLEND_ALPHA]=alpha;
    }}
  } restore{rf,regs[XE_GPU_REG_RB_BLENDCONTROL0],regs[XE_GPU_REG_RB_BLEND_RED],regs[XE_GPU_REG_RB_BLEND_GREEN],regs[XE_GPU_REG_RB_BLEND_BLUE],regs[XE_GPU_REG_RB_BLEND_ALPHA]};
  for(unsigned i=XE_GPU_REG_SHADER_CONSTANT_000_X+1024;i<=XE_GPU_REG_SHADER_CONSTANT_511_W;i++){
    if(regs[i]!=0x3e4ccdf1u)continue;
    static auto log=std::fopen("../../logs/cuehide_blend.txt","w");
    static unsigned n=0;
    if(log&&n++<200){std::fprintf(log,"%u %u %x\n",index_count,i,restore.b);std::fflush(log);}
    if(index_count==417||index_count==109){
      restore.active=true;
      rf[XE_GPU_REG_RB_BLENDCONTROL0]=(restore.b&0xffff0000u)|0xd0cu;
      rf[XE_GPU_REG_RB_BLEND_RED]=rf[XE_GPU_REG_RB_BLEND_GREEN]=rf[XE_GPU_REG_RB_BLEND_BLUE]=rf[XE_GPU_REG_RB_BLEND_ALPHA]=0x3e4ccccd;
    }
    break;
  }
'''+mark))
commands=sp.check_output(['ninja','-f','build-Release.ninja','-t','commands','rexgpu-xenos'],cwd=sdk,text=True).splitlines()
obj='src/graphics/CMakeFiles/rexgpu-xenos.dir/Release/d3d12/command_processor.cpp.obj'
cc=next(c for c in commands if c.endswith(src.as_posix())).replace(src.as_posix(),'cuehide.cpp').replace(obj,'cuehide.obj').replace(obj.replace('/','\\'),'cuehide.obj')
link=commands[-1].replace(obj,'cuehide.obj').replace(str(r/'third_party/rexglue-sdk/out/win-amd64/Release/rexgpu-xenos'),str(dest/'rexgpu-xenos'))
assert 'cuehide.obj' in link and str(dest/'rexgpu-xenos.dll') in link
cc+=' -I'+src.parent.as_posix()
for c in [cc,link]:sp.run(c,cwd=sdk,check=True)
for f in ['rexruntime.dll','rrxx.toml']:shutil.copy2(d/f,dest/f)


shutil.copy2(d/'spectate/rrxx-still.exe',dest/'rrxx-cuehide.exe')
shutil.copy2(d/'spectate/rrxx.toml',dest/'rrxx.toml')
out=w.parent/'outputs'
(out/'RRXX-JP-CueHide.cmd').write_text((out/'RRXX-JP-Still.cmd').read_text().replace('spectate\\rrxx-still','cuehide\\rrxx-cuehide').replace('still_test','cuehide_test'))
