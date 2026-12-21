from pathlib import Path
import subprocess as sp,shutil
w=Path('work')
r=Path('C:/rrxx/rrxx-recomp')
d=r/'build/dev-release-opt'
dest=d/'shadowcam'
dest.mkdir(exist_ok=True)
for f in ['rrxx.toml','rexruntime.dll','rexgpu-xenos.dll']:shutil.copy2(d/'redvalley'/f,dest/f)
new=d/'shadowcambuild'
shutil.copytree(d/'skyfloorbuild',new,dirs_exist_ok=True)
f=new/'f6cam.h'
s=f.read_text()
key=' if(!active&&!same)return;'
assert key in s
s=s.replace('float original[16]','float basePose[16]{},lastPose[16]{},original[16]').replace(key,''' bool ours=s.id==obj;
 for(int i=0;i<16;++i)if(read(96+i*4)!=s.lastPose[i])ours=false;
 if(active||ours){
  for(int i=0;i<16;++i){
   if(!ours)s.basePose[i]=read(96+i*4);
   s.lastPose[i]=active?p[i]:s.basePose[i];
   write(96+i*4,s.lastPose[i]);
  }
 }
 if(!active&&!same){s.id=0;return;}''')
f.write_text(s)
name='rrxx_recomp.42.cpp'
f=new/name
s=(r/'generated/default'/name).read_text()
a=(new/'rrxx_recomp.11.cpp').read_text()
h=a.index('const unsigned obj=ctx.r31.u32;',a.index('DEFINE_REX_FUNC(sub_82181D50)'))
hook=a[h:a.index(' // addi r30,r31,416',h)]
i=s.index('sub_821EA6C0(ctx, base);',s.index('DEFINE_REX_FUNC(sub_82181EC8)'))
f.write_text('#include "f6cam.h"\n'+s[:i]+'{\n'+hook+'\n'+s[i:])
s=(d/'skyfloor.ninja').read_text().replace('skyfloorbuild','shadowcambuild').replace('skyfloor/rrxx-skyfloor.exe','shadowcam/rrxx-shadowcam.exe')
s=s.replace('C$:/rrxx/rrxx-recomp/generated/default/'+name+' ','shadowcambuild/'+name+' ').replace('/'+name+'.obj','/shadowcambuild_'+name+'.obj')
assert ' shadowcambuild/'+name in s
(d/'shadowcam.ninja').write_text(s)
sp.run(['ninja','-C',str(d),'-f','shadowcam.ninja','shadowcam/rrxx-shadowcam.exe','-j5'],check=True)
out=Path('outputs')
(out/'RRXX-JP-shadowcam.cmd').write_text((out/'RRXX-JP-redvalley.cmd').read_text().replace('redvalley','shadowcam'))
