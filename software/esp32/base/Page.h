#pragma once
const char PAGE[] PROGMEM = R"PAGE(
<!doctype html>
<html lang="zh-CN">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <meta name="theme-color" content="#153f32">
  <title>鲜序 · 保鲜盒</title>
  <style>
    :root{font-family:system-ui,-apple-system,"Microsoft YaHei",sans-serif;color:#18372d;background:#f3f5ef;font-synthesis:none}
    *{box-sizing:border-box}body{margin:0}button,input{font:inherit}button{cursor:pointer}main{max-width:560px;margin:auto;padding:24px 18px 110px}
    .top{display:flex;align-items:center;justify-content:space-between;margin:2px 2px 20px}.brand{font-size:23px;font-weight:800;letter-spacing:.06em}.brand small{font-size:10px;letter-spacing:.18em;color:#748c78;display:block}.pill{border-radius:99px;padding:8px 12px;background:#e4eee5;color:#286345;font-size:12px;font-weight:700}.pill.off{background:#f1e9e2;color:#956c55}
    h1{font-size:30px;line-height:1.25;margin:0 0 9px}h2{font-size:19px;margin:0 0 13px}h3{font-size:15px;margin:0 0 10px}p{margin:0;color:#738177;line-height:1.6}.muted{color:#738177;font-size:13px}.page{display:none}.page.active{display:block}
    .hero{background:linear-gradient(135deg,#123a2d,#286a4b 70%,#41876a);color:white;border-radius:28px;padding:24px;position:relative;overflow:hidden;box-shadow:0 14px 30px #15442a24}.hero:after{content:"";position:absolute;width:190px;height:190px;border:1px solid #ffffff28;border-radius:50%;right:-65px;top:-50px;box-shadow:0 0 0 35px #ffffff0b,0 0 0 75px #ffffff08}.hero>*{position:relative;z-index:1}.hero .eyebrow{font-size:12px;letter-spacing:.16em;color:#bde9c8;margin-bottom:16px}.hero h1{max-width:290px}.hero p{color:#d1e6d7;font-size:14px;max-width:290px}.hero .hero-bottom{margin-top:34px;display:flex;align-items:center;gap:10px;font-size:14px}.light-dot{width:13px;height:13px;border-radius:50%;background:#aeb8af;display:inline-block;box-shadow:0 0 0 5px #ffffff23}.light-dot.g{background:#66db84}.light-dot.y{background:#ffc852}.light-dot.r{background:#ff7670}.light-dot.o{background:#b8c4bd}
    .section-head{display:flex;justify-content:space-between;align-items:end;margin:25px 3px 12px}.section-head h2{margin:0}.section-head button{border:0;background:none;color:#24714b;font-size:13px;font-weight:700}
    .grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}.card{background:white;border-radius:22px;padding:18px;min-width:0;box-shadow:0 6px 22px #1f3c2110}.metric-label{font-size:13px;color:#76877a}.metric-value{font-size:clamp(20px,5.5vw,27px);font-weight:800;letter-spacing:-.04em;margin-top:9px;white-space:nowrap}.metric-value small{font-size:12px;font-weight:600;margin-left:2px}.metric-foot{font-size:11px;color:#99a69b;margin-top:8px}.record-name{font-size:21px;font-weight:800;margin:6px 0}.record-row{display:flex;align-items:center;gap:13px}.record-icon{width:48px;height:48px;background:#e7f1e7;color:#276346;border-radius:16px;display:grid;place-items:center;font-size:22px;flex:none}.record-details{flex:1;min-width:0}.tag{display:inline-block;background:#e9f3e9;color:#2e7149;border-radius:8px;padding:5px 8px;font-size:11px;font-weight:700;flex:none}.tag.late{background:#ffece8;color:#bc5143}.tag.soon{background:#fff3d9;color:#a97715}
    .page-title{margin:7px 3px 22px}.page-title p{font-size:14px}.field{margin-top:16px}.field label{display:block;font-size:13px;font-weight:700;margin-bottom:8px}.field input{display:block;width:100%;padding:13px 14px;border:1px solid #dce5dc;border-radius:13px;background:#fbfcfa;color:#193d2a;outline:none}.field input:focus{border-color:#4c9b69;box-shadow:0 0 0 3px #4c9b6925}.btn{width:100%;border:0;border-radius:14px;padding:14px;background:#246946;color:white;font-weight:700;margin-top:19px}.btn.secondary{background:#edf2ec;color:#346348;margin-top:9px}.button-row{display:flex;gap:9px}.button-row .btn{margin-top:10px}
    .history-list{display:grid;gap:9px}.history-item{display:flex;justify-content:space-between;gap:10px;padding:12px 0;border-bottom:1px solid #edf0eb}.history-item:last-child{border-bottom:0}.history-item strong{font-size:14px}.history-item span{font-size:12px;color:#7c8d80;text-align:right}.empty{text-align:center;padding:25px 8px;color:#91a194;font-size:13px}
    .chart{width:100%;height:130px;display:block}.chart-title{display:flex;justify-content:space-between;align-items:center}.chart-title b{font-size:15px}.chart-title span{font-size:12px;color:#78917e}.device-row{display:flex;justify-content:space-between;border-bottom:1px solid #eef1eb;padding:13px 0;font-size:14px}.device-row:last-child{border-bottom:0}.device-row span:last-child{font-weight:700}.steps{display:grid;gap:11px}.step{display:flex;gap:12px;align-items:flex-start}.step b{height:27px;width:27px;border-radius:9px;background:#e7f1e6;color:#2b6f49;display:grid;place-items:center;flex:none;font-size:13px}.step div{font-size:14px;line-height:1.55}.legend{display:flex;align-items:center;gap:11px;margin:12px 0;font-size:13px}.legend .light-dot{box-shadow:none}.notice{background:#f9f2df;border-radius:16px;padding:14px;color:#7b662b;font-size:12px;line-height:1.55;margin-top:17px}
    nav{position:fixed;bottom:0;left:0;right:0;background:#fffffff2;backdrop-filter:blur(15px);border-top:1px solid #e7ede7;display:flex;justify-content:center;padding:8px 8px calc(8px + env(safe-area-inset-bottom));z-index:10}nav .inner{display:flex;max-width:560px;width:100%;justify-content:space-around}nav button{background:none;border:0;color:#91a096;min-width:63px;padding:5px 8px;font-size:11px}nav button b{display:block;font-size:20px;line-height:1.25;margin-bottom:3px;font-weight:500}nav button.active{color:#236b47;font-weight:800}
    #toast{position:fixed;left:50%;bottom:90px;transform:translateX(-50%);background:#1c4030;color:white;padding:10px 15px;border-radius:99px;font-size:13px;opacity:0;pointer-events:none;transition:opacity .2s;z-index:12;white-space:nowrap}#toast.show{opacity:1}
  </style>
</head>
<body>
  <main>
    <div class="top"><div class="brand">鲜序<small>FRESHLY · LIVE</small></div><div class="pill off" id="connection">正在连接</div></div>
    <section id="home" class="page active">
      <div class="hero"><div class="eyebrow">保鲜盒 · 日期提醒</div><h1 id="heroTitle">让每一份食材都有计划</h1><p id="heroSubtitle">添加一份食材，盒子会根据你设置的日期提示灯色。</p><div class="hero-bottom"><i id="heroDot" class="light-dot o"></i><strong id="heroLight">灯光关闭</strong></div></div>
      <div class="section-head"><h2>盒内实测</h2><button onclick="showPage('device')">查看趋势 ›</button></div>
      <div class="grid"><div class="card"><div class="metric-label">温度</div><div class="metric-value" id="homeTemp">—</div><div class="metric-foot">DS18B20 · °C</div></div><div class="card"><div class="metric-label">气压</div><div class="metric-value" id="homePressure">—</div><div class="metric-foot">BMP280 · kPa</div></div></div>
      <div class="section-head"><h2>当前食材</h2><button onclick="showPage('records')">管理记录 ›</button></div>
      <div class="card record-row"><div class="record-icon">▢</div><div class="record-details"><div class="record-name" id="homeFood">暂无记录</div><div class="muted" id="homeDue">设置计划食用日期后开始提醒</div></div><span class="tag" id="homeTag">待设置</span></div>
    </section>
    <section id="records" class="page">
      <div class="page-title"><h1>食材记录</h1><p>这个展示盒一次记录一份食材，结束后可保存下一份。</p></div>
      <div class="card"><h2>正在存放</h2><div class="record-name" id="recordFood">暂无记录</div><p id="recordDue">填写下方内容开始。</p></div>
      <div class="card" style="margin-top:14px"><h2>添加或修改</h2><div class="field"><label for="name">食材名称</label><input id="name" maxlength="40" placeholder="例如：苹果"></div><div class="field"><label for="due">计划食用日期</label><input id="due" type="date"></div><button class="btn" onclick="saveRecord()">保存记录并更新灯色</button><button class="btn secondary" onclick="finishRecord()">结束这份记录</button></div>
      <div class="section-head"><h2>最近完成</h2><span class="muted">保存在底座中</span></div><div class="card"><div id="history" class="history-list"><div class="empty">还没有完成的记录</div></div></div>
    </section>
    <section id="device" class="page">
      <div class="page-title"><h1>设备实况</h1><p>来自盒子传感器的实时读数，每两秒更新。</p></div>
      <div class="grid"><div class="card"><div class="metric-label">实测温度</div><div class="metric-value" id="deviceTemp">—</div><div class="metric-foot">单位 °C</div></div><div class="card"><div class="metric-label">实测气压</div><div class="metric-value" id="devicePressure">—</div><div class="metric-foot">单位 kPa</div></div></div>
      <div class="card" style="margin-top:14px"><div class="chart-title"><b>温度趋势</b><span>最近约 1 分钟</span></div><canvas class="chart" id="tempChart"></canvas></div>
      <div class="card" style="margin-top:14px"><div class="chart-title"><b>气压趋势</b><span>最近约 1 分钟</span></div><canvas class="chart" id="pressureChart"></canvas></div>
      <div class="card" style="margin-top:14px"><h2>连接状态</h2><div class="device-row"><span>盒子数据</span><span id="deviceStatus">连接中</span></div><div class="device-row"><span>底座热点</span><span>Xianxu-Box</span></div><div class="device-row"><span>当前日期</span><span id="deviceToday">—</span></div></div>
    </section>
    <section id="guide" class="page">
      <div class="page-title"><h1>展示说明</h1><p>手机连接底座热点后，整套展示无需电脑。</p></div>
      <div class="card"><h2>使用步骤</h2><div class="steps"><div class="step"><b>1</b><div>给底座和盒子供电，确认盒子与底座的串口导线连接。</div></div><div class="step"><b>2</b><div>手机连接 <strong>Xianxu-Box</strong> 热点，在浏览器打开 <strong>192.168.4.1</strong>。</div></div><div class="step"><b>3</b><div>在“记录”中填写食材和计划食用日期，灯色随日期自动更新。</div></div><div class="step"><b>4</b><div>展示下一份时结束当前记录，再填写新食材。</div></div></div></div>
      <div class="card" style="margin-top:14px"><h2>灯色规则</h2><div class="legend"><i class="light-dot g"></i><span>绿灯 · 距计划日期至少 2 天</span></div><div class="legend"><i class="light-dot y"></i><span>黄灯 · 距计划日期 1 天</span></div><div class="legend"><i class="light-dot r"></i><span>红灯 · 当天或已过计划日期</span></div><div class="notice">灯色按用户填写的日期提醒，不代表传感器检测了食材真实新鲜度。温度与气压为盒内实测数据。</div></div>
    </section>
  </main>
  <nav><div class="inner"><button class="active" data-page="home" onclick="showPage('home')"><b>⌂</b>首页</button><button data-page="records" onclick="showPage('records')"><b>▤</b>记录</button><button data-page="device" onclick="showPage('device')"><b>◉</b>设备</button><button data-page="guide" onclick="showPage('guide')"><b>ⓘ</b>说明</button></div></nav>
  <div id="toast"></div>
  <script>
    const $=id=>document.getElementById(id);
    const colorText={g:'绿灯 · 日期尚早',y:'黄灯 · 明天食用',r:'红灯 · 今天或已过日期',o:'灯光关闭'};
    let firstLoad=true,historyLoaded=false,tempPoints=[],pressurePoints=[];
    function today(){let d=new Date();return [d.getFullYear(),String(d.getMonth()+1).padStart(2,'0'),String(d.getDate()).padStart(2,'0')].join('-')}
    function showPage(page){document.querySelectorAll('.page').forEach(x=>x.classList.toggle('active',x.id===page));document.querySelectorAll('nav button').forEach(x=>x.classList.toggle('active',x.dataset.page===page));scrollTo(0,0);if(page==='records')loadHistory();if(page==='device'){draw('tempChart',tempPoints,'#369f6a');draw('pressureChart',pressurePoints,'#d79042')}}
    function toast(message){let x=$('toast');x.textContent=message;x.classList.add('show');setTimeout(()=>x.classList.remove('show'),2600)}
    function appendPoint(list,value){if(value==null)return;list.push(Number(value));if(list.length>30)list.shift()}
    function draw(id,values,color){let canvas=$(id),rect=canvas.getBoundingClientRect();if(!rect.width)return;let dpr=devicePixelRatio||1;canvas.width=rect.width*dpr;canvas.height=rect.height*dpr;let ctx=canvas.getContext('2d');ctx.scale(dpr,dpr);let w=rect.width,h=rect.height;ctx.strokeStyle='#e8efe8';ctx.beginPath();for(let i=1;i<4;i++){ctx.moveTo(0,h*i/4);ctx.lineTo(w,h*i/4)}ctx.stroke();if(values.length<2)return;let lo=Math.min(...values),hi=Math.max(...values),pad=Math.max((hi-lo)*.25,.08);lo-=pad;hi+=pad;ctx.strokeStyle=color;ctx.lineWidth=2.5;ctx.lineJoin='round';ctx.beginPath();values.forEach((v,i)=>{let x=i*w/Math.max(29,values.length-1),y=h-8-(v-lo)/(hi-lo)*(h-16);i?ctx.lineTo(x,y):ctx.moveTo(x,y)});ctx.stroke()}
    function render(x){let online=x.online,temperature=online&&x.temperature!=null?Number(x.temperature).toFixed(2):null,pressure=online&&x.pressure!=null?Number(x.pressure).toFixed(2):null;
      $('connection').textContent=online?'● 设备在线':'○ 等待盒子';$('connection').classList.toggle('off',!online);
      $('homeTemp').innerHTML=temperature?temperature+'<small>°C</small>':'—';$('homePressure').innerHTML=pressure?pressure+'<small>kPa</small>':'—';$('deviceTemp').innerHTML=$('homeTemp').innerHTML;$('devicePressure').innerHTML=$('homePressure').innerHTML;
      $('deviceStatus').textContent=online?'实时更新':'等待传感器';$('deviceToday').textContent=x.today||today();
      let name=x.name||'暂无记录',due=x.due||'',days=x.days;
      $('heroTitle').textContent=x.name?name+'，记得按时享用':'让每一份食材都有计划';$('heroSubtitle').textContent=due?'计划食用日期 '+due:'添加一份食材，盒子会根据你设置的日期提示灯色。';
      $('heroLight').textContent=colorText[x.light]||colorText.o;$('heroDot').className='light-dot '+(x.light||'o');
      $('homeFood').textContent=name;$('recordFood').textContent=name;
      let dueText=due?(days>=0?'计划食用 '+due+' · 还剩 '+days+' 天':'计划食用 '+due+' · 已过 '+(-days)+' 天'):'设置计划食用日期后开始提醒';
      $('homeDue').textContent=dueText;$('recordDue').textContent=dueText;
      $('homeTag').textContent=due?(days>=2?'距日期尚早':days===1?'明天食用':'已到日期'):'待设置';$('homeTag').className='tag '+(due?(days>=2?'':days===1?'soon':'late'):'');
      if(firstLoad){$('name').value=x.name||'';$('due').value=due;firstLoad=false}
      if(online){appendPoint(tempPoints,x.temperature);appendPoint(pressurePoints,x.pressure)}
      if($('device').classList.contains('active')){draw('tempChart',tempPoints,'#369f6a');draw('pressureChart',pressurePoints,'#d79042')}
    }
    async function refresh(){try{let r=await fetch('/api/state?today='+today(),{cache:'no-store'});if(!r.ok)throw Error('设备连接失败');render(await r.json())}catch(e){$('connection').textContent='○ 无法连接底座';$('connection').classList.add('off')}}
    async function saveRecord(){let name=$('name').value.trim(),due=$('due').value;if(!name||!due){toast('请填写食材名称和日期');return}try{let body=new URLSearchParams({name,due,today:today()});let r=await fetch('/api/record',{method:'POST',body});if(!r.ok)throw Error(await r.text());render(await r.json());toast('记录已保存，灯色已更新')}catch(e){toast(e.message)}}
    async function finishRecord(){if(!$('recordFood').textContent||$('recordFood').textContent==='暂无记录'){toast('当前没有食材记录');return}try{let r=await fetch('/api/clear',{method:'POST',body:new URLSearchParams({today:today()})});if(!r.ok)throw Error('结束记录失败');$('name').value='';$('due').value='';render(await r.json());loadHistory();toast('记录已完成')}catch(e){toast(e.message)}}
    async function loadHistory(){try{let r=await fetch('/api/history',{cache:'no-store'});let list=await r.json();let root=$('history');root.replaceChildren();if(!list.length){root.innerHTML='<div class="empty">还没有完成的记录</div>';return}list.slice().reverse().forEach(item=>{let row=document.createElement('div');row.className='history-item';let left=document.createElement('strong');left.textContent=item.name;let right=document.createElement('span');right.textContent='计划 '+item.due+'\n完成 '+item.ended;row.append(left,right);root.append(row)})}catch(e){$('history').textContent='暂时无法读取历史记录'}}
    refresh();setInterval(refresh,2000);addEventListener('resize',()=>{draw('tempChart',tempPoints,'#369f6a');draw('pressureChart',pressurePoints,'#d79042')});
  </script>
</body>
</html>

)PAGE";
