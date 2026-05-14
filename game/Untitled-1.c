!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<title>三关卡闯关合集</title>
<style>
*{margin:0;padding:0;box-sizing:border-box;}
body{
    background:#000;
    display:flex;
    justify-content:center;
    align-items:center;
    height:100vh;
    flex-direction:column;
    color:#fff;
    font-family:Microsoft YaHei,sans-serif;
}
canvas{
    border:4px solid #09f;
    border-radius:10px;
    background:#001f3f;
}
#tip{
    margin-bottom:10px;
    font-size:24px;
    color:#ffdd00;
    font-weight:bold;
    text-align:center;
}
#startBtn{
    padding:12px 30px;
    font-size:20px;
    background:#ffdd00;
    color:#000;
    font-weight:bold;
    border:none;
    border-radius:10px;
    cursor:pointer;
    margin-bottom:10px;
}
</style>
</head>
<body>
 
<div id="tip">点击开始 第一关：海底大冒险</div>
<button id="startBtn">开始游戏</button>
<canvas id="game"></canvas>
 
<script>
const tip = document.getElementById("tip");
const startBtn = document.getElementById("startBtn");
const canvas = document.getElementById("game");
const ctx = canvas.getContext("2d");
 
// 统一设置画布大小
canvas.width = 800;
canvas.height = 600;
const W = 800, H = 600;
 
// ========== 全局关卡控制 ==========
let nowLevel = 1;   // 1海底 2打地鼠 3推箱子
const maxLevel = 3;
 
// 全局游戏状态
let gameStarted = false;
let gameOver = false;
let timer = null;
let moleTimer = null;
 
// ========== 全局音效 ==========
const collectSound = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-arcade-game-jump-coin-216.wav");
const hitSound    = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-animated-lose-funny-whistle-174.wav");
const winSound    = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-video-game-win-2020.wav");
const bgMusic     = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-underwater-ambiance-1207.mp3");
const moveSound   = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-retro-arcade-game-notification-2719.wav");
const goodSound   = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-animated-character-win-jingle-1908.wav");
const loseSound   = new Audio("https://assets.mixkit.co/sfx/preview/mixkit-losing-bleeps-2028.wav");
 
bgMusic.volume = 0.2;
bgMusic.loop = true;
 
// 按键监听
let keys = {};
document.addEventListener("keydown", e => keys[e.key] = true);
document.addEventListener("keyup", e => keys[e.key] = false);
 
// ========== 关卡切换函数 ==========
function nextLevel(){
    nowLevel++;
    if(nowLevel > maxLevel){
        // 全部通关
        tip.innerText = "恭喜！三关全部闯关成功！";
        gameOver = true;
        return;
    }
    // 重置状态 准备下一关
    resetAllState();
    if(nowLevel === 2){
        tip.innerText = "点击开始 第二关：打地鼠";
    }else if(nowLevel === 3){
        tip.innerText = "点击开始 第三关：推箱子";
    }
    startBtn.style.display = "block";
}
 
function resetAllState(){
    clearInterval(timer);
    clearInterval(moleTimer);
    gameStarted = false;
    gameOver = false;
    keys = {};
}
 
// ==============================================
// 第一关：非洲酋长海底大冒险 变量与逻辑
// ==============================================
let player = {x: W/2, y: H/2, speed: 5, anim: 0};
let rings = [];
let collectedRings = [];
const totalRings = 5;
let sharks = [];
let fishShadows = [];
let waveOffset = 0;
let timeLeft1 = 35;
 
function initRings() {
    rings = [];
    for(let i=0;i<totalRings;i++){
        rings.push({
            x: 80 + Math.random()*(W-160),
            y: 60 + Math.random()*(H-120),
            r: 18,
            collected: false
        });
    }
}
function initSharks() {
    sharks = [
        {x: 50, y: 50, tx: W-50, ty: H-50, speed: 2.2},
        {x: W-50, y: 50, tx: 50, ty: H-50, speed: 2.0}
    ];
}
function getRandomEdgePoint(){
    let margin = 60;
    let side = Math.floor(Math.random()*4);
    if(side === 0) return {x: margin, y: margin + Math.random()*(H - margin*2)};
    if(side === 1) return {x: W - margin, y: margin + Math.random()*(H - margin*2)};
    if(side === 2) return {x: margin + Math.random()*(W - margin*2), y: margin};
    return {x: margin + Math.random()*(W - margin*2), y: H - margin};
}
function initFishShadows() {
    fishShadows = [];
    for(let i=0;i<5;i++){
        fishShadows.push({
            x: Math.random() * W,
            y: 50 + Math.random() * (H-100),
            size: 60 + Math.random() * 40,
            speed: 0.6 + Math.random() * 0.5,
            dir: Math.random() > 0.5 ? 1 : -1
        });
    }
}
function level1Fail(msg) {
    clearInterval(timer);
    gameOver = true;
    tip.innerText = msg;
    hitSound.play().catch(()=>{});
    setTimeout(()=>{
        resetAllState();
        tip.innerText = "点击重新开始 第一关：海底大冒险";
        startBtn.style.display = "block";
    },1500);
}
function level1Win() {
    clearInterval(timer);
    gameOver = true;
    tip.innerText = "第一关通关！即将进入第二关...";
    winSound.play().catch(()=>{});
    setTimeout(nextLevel, 2000);
}
function startLevel1(){
    gameStarted = true;
    gameOver = false;
    startBtn.style.display = "none";
    bgMusic.play().catch(()=>{});
    player.x = W/2; player.y = H/2;
    collectedRings = [];
    initRings(); initSharks(); initFishShadows();
    timeLeft1 = 35;
    tip.innerText = `剩余时间：${timeLeft1} 秒 | 已收集：0/${totalRings}`;
    timer = setInterval(()=>{
        timeLeft1--;
        tip.innerText = `剩余时间：${timeLeft1} 秒 | 已收集：${collectedRings.length}/${totalRings}`;
        if(timeLeft1 <= 0) level1Fail("时间到！游戏失败");
    },1000);
}
function drawLevel1(){
    if(!gameStarted || gameOver) return;
    waveOffset += 0.03;
    player.anim += 0.2;
    // 海洋背景
    let g = ctx.createLinearGradient(0,0,0,H);
    g.addColorStop(0,"#0077be");
    g.addColorStop(1,"#001f3f");
    ctx.fillStyle = g;
    ctx.fillRect(0,0,W,H);
    // 波浪
    ctx.fillStyle = "#2394dd";
    for(let x=0;x<W;x+=8){
        let y = 15 + Math.sin(waveOffset + x*0.05)*8;
        ctx.fillRect(x,y,4,3);
    }
    // 黑色大鱼影子
    ctx.fillStyle = "#00000033";
    for(let f of fishShadows){
        f.x += f.speed * f.dir;
        if(f.x < -50) f.dir = 1;
        if(f.x > W+50) f.dir = -1;
        ctx.beginPath();
        ctx.ellipse(f.x, f.y, f.size, f.size*0.4, 0, 0, Math.PI*2);
        ctx.fill();
    }
    // 玩家移动
    if(keys["ArrowUp"] && player.y > 30) player.y -= player.speed;
    if(keys["ArrowDown"] && player.y < H-30) player.y += player.speed;
    if(keys["ArrowLeft"] && player.x > 25) player.x -= player.speed;
    if(keys["ArrowRight"] && player.x < W-25) player.x += player.speed;
    // 游泳圈
    for(let r of rings){
        if(r.collected) continue;
        ctx.strokeStyle = "#ffdd00";
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.arc(r.x, r.y, r.r, 0, Math.PI*2);
        ctx.stroke();
        let dx = player.x - r.x;
        let dy = player.y - r.y;
        if(Math.hypot(dx,dy) < 30){
            r.collected = true;
            collectedRings.push(r);
            collectSound.currentTime = 0;
            collectSound.play().catch(()=>{});
        }
    }
    // 跟随游泳圈
    for(let i=0;i<collectedRings.length;i++){
        let angle = player.anim + i*0.5;
        let rx = player.x + Math.sin(angle)*22;
        let ry = player.y + 30 + Math.cos(angle)*6;
        ctx.strokeStyle = "#ffdd00";
        ctx.lineWidth = 3;
        ctx.beginPath();
        ctx.arc(rx, ry, 14, 0, Math.PI*2);
        ctx.stroke();
    }
    if(collectedRings.length >= totalRings){
        level1Win();
        return;
    }
    // 鲨鱼
    for(let s of sharks){
        let dx = s.tx - s.x;
        let dy = s.ty - s.y;
        let dist = Math.hypot(dx, dy);
        if(dist > 5){
            s.x += dx / dist * s.speed;
            s.y += dy / dist * s.speed;
        }else{
            let np = getRandomEdgePoint();
            s.tx = np.x; s.ty = np.y;
        }
        // 绘制鲨鱼
        ctx.fillStyle = "#93d2ff";
        ctx.beginPath();
        ctx.moveTo(s.x, s.y);
        ctx.quadraticCurveTo(s.x - 40, s.y - 20, s.x - 80, s.y - 8);
        ctx.lineTo(s.x - 80, s.y + 8);
        ctx.quadraticCurveTo(s.x - 40, s.y + 20, s.x, s.y);
        ctx.fill();
        ctx.fillStyle = "#72b6e9";
        ctx.beginPath();
        ctx.moveTo(s.x - 30, s.y);
        ctx.lineTo(s.x - 25, s.y - 18);
        ctx.lineTo(s.x - 42, s.y - 5);
        ctx.fill();
        ctx.beginPath();
        ctx.moveTo(s.x - 80, s.y);
        ctx.lineTo(s.x - 100, s.y - 14);
        ctx.lineTo(s.x - 100, s.y + 14);
        ctx.fill();
        ctx.fillStyle = "#ffffff";
        ctx.beginPath();
        ctx.arc(s.x - 10, s.y, 8, 0, Math.PI);
        ctx.fill();
        ctx.fillStyle = "#fff";
        for(let t=0; t<6; t++){
            let tx = s.x - 13 + t * 4;
            ctx.fillRect(tx, s.y - 1, 1.5, 4);
        }
        ctx.fillStyle = "#000";
        ctx.beginPath();
        ctx.arc(s.x - 14, s.y - 5, 2.5, 0, Math.PI*2);
        ctx.fill();
        // 碰撞
        if(Math.hypot(player.x - s.x, player.y - s.y) < 45){
            level1Fail("碰到鲨鱼！游戏失败");
            return;
        }
    }
    // 绘制酋长
    let cx = player.x;
    let cy = player.y;
    let swim = Math.sin(player.anim)*4;
    ctx.fillStyle = "#1A1107";
    ctx.fillRect(cx-12, cy-22, 24, 22);
    ctx.fillRect(cx-8, cy, 16, 22);
    ctx.fillStyle = "#000";
    for(let i=0;i<8;i++) ctx.fillRect(cx-12 + i*3, cy-24, 2, 4);
    ctx.fillStyle = "#000";
    ctx.fillRect(cx-9, cy-16, 6,4);
    ctx.fillRect(cx+3, cy-16, 6,4);
    ctx.fillRect(cx-3, cy-15, 6,1);
    ctx.fillStyle = "#fff";
    ctx.fillRect(cx-7, cy-15,2,2);
    ctx.fillRect(cx+5, cy-15,2,2);
    ctx.fillStyle = "#2d882d";
    for(let i=0;i<10;i++){
        let x = cx-15 + i*3;
        ctx.beginPath();
        ctx.moveTo(x, cy+22);
        ctx.lineTo(x+2, cy+22);
        ctx.lineTo(x+1, cy+32 + swim);
        ctx.fill();
    }
    ctx.fillStyle = "#0F0071";
    let legA = Math.sin(player.anim*1.5)*6;
    let legB = Math.cos(player.anim*1.5)*6;
    ctx.fillRect(cx-6 + legA, cy+32 + swim, 4,12);
    ctx.fillRect(cx+2 + legB, cy+32 + swim, 4,12);
}
 
// ==============================================
// 第二关：打小黑妞 变量与逻辑
// ==============================================
const GAME_TIME2 = 30;
const NEED_HIT2 = 3;
const HOLE_COUNT2 = 12;
const holes = [
    { x: 100, y: 100 }, { x: 300, y: 100 }, { x: 500, y: 100 },
    { x: 150, y: 220 }, { x: 350, y: 220 }, { x: 500, y: 220 },
    { x: 100, y: 340 }, { x: 300, y: 340 }, { x: 450, y: 340 },
    { x: 150, y: 460 }, { x: 350, y: 460 }, { x: 500, y: 460 }
];
let timeLeft2 = GAME_TIME2;
let score2 = 0;
let currentHole = -1;
let animTime2 = 0;
 
function startLevel2(){
    gameStarted = true;
    gameOver = false;
    startBtn.style.display = "none";
    score2 = 0;
    timeLeft2 = GAME_TIME2;
    currentHole = -1;
    tip.innerText = `时间：${timeLeft2}秒 | 击中：${score2}/${NEED_HIT2}`;
    timer = setInterval(() => {
        timeLeft2--;
        tip.innerText = `时间：${timeLeft2}秒 | 击中：${score2}/${NEED_HIT2}`;
        if (timeLeft2 <= 0) {
            level2Lose();
        }
    }, 1000);
    moleTimer = setInterval(() => {
        if (gameOver) return;
        let newHole;
        do {
            newHole = Math.floor(Math.random() * HOLE_COUNT2);
        } while (newHole === currentHole);
        currentHole = newHole;
    }, 600);
}
function level2Win() {
    clearInterval(timer);
    clearInterval(moleTimer);
    gameOver = true;
    tip.innerText = "第二关通关！即将进入第三关...";
    winSound.play().catch(() => {});
    setTimeout(nextLevel, 2000);
}
function level2Lose() {
    clearInterval(timer);
    clearInterval(moleTimer);
    gameOver = true;
    tip.innerText = `时间到！只击中${score2}次，游戏失败`;
    loseSound.play().catch(() => {});
    setTimeout(()=>{
        resetAllState();
        tip.innerText = "点击重新开始 第二关：打地鼠";
        startBtn.style.display = "block";
    },1500);
}
function drawMound(cx, cy) {
    const r = 40;
    ctx.fillStyle = "#d4b47f";
    ctx.beginPath();
    ctx.arc(cx, cy, r, 0, Math.PI * 2);
    ctx.fill();
    ctx.fillStyle = "#e6c999";
    ctx.beginPath();
    ctx.ellipse(cx - 6, cy - 5, r*0.75, r*0.7, 0, 0, Math.PI*2);
    ctx.fill();
    ctx.fillStyle = "#b89a68";
    ctx.beginPath();
    ctx.arc(cx, cy, r * 0.5, 0, Math.PI * 2);
    ctx.fill();
    ctx.fillStyle = "#c9a67b";
    for (let i = 0; i < 12; i++) {
        let ang = Math.random() * Math.PI * 2;
        let rr = Math.random() * r * 0.7;
        let size = 1.5 + Math.random() * 2.5;
        let x = cx + Math.cos(ang) * rr;
        let y = cy + Math.sin(ang) * rr;
        ctx.beginPath();
        ctx.arc(x, y, size, 0, Math.PI * 2);
        ctx.fill();
    }
}
function drawCharacter(x, y, animTime) {
    let jump = Math.sin(animTime) * 3;
    let cy = y - 20 + jump;
    let cx = x;
    let legWave = Math.sin(animTime * 2) * 3;
    ctx.fillStyle = "#1A1107";
    ctx.fillRect(cx - 10, cy - 26, 20, 20);
    ctx.fillStyle = "#000000";
    for (let i = 0; i < 7; i++) {
        let w = i % 2 == 0 ? 3 : 2;
        ctx.fillRect(cx - 10 + i * 3, cy - 28, w, 6);
    }
    ctx.fillStyle = "#1A1107";
    ctx.fillRect(cx - 7, cy - 6, 14, 16);
    ctx.fillRect(cx - 11, cy - 4, 4, 10);
    ctx.fillRect(cx + 7, cy - 4, 4, 10);
    ctx.fillStyle = "#2d882d";
    for (let i = 0; i < 9; i++) {
        let px = cx - 16 + i * 4;
        ctx.beginPath();
        ctx.moveTo(px, cy + 8);
        ctx.lineTo(px + 2, cy + 8);
        ctx.lineTo(px + 1, cy + 18);
        ctx.closePath();
        ctx.fill();
    }
    ctx.fillStyle = "#0F0701";
    ctx.fillRect(cx - 5 + legWave, cy + 18, 4, 10);
    ctx.fillRect(cx + 1 - legWave, cy + 18, 4, 10);
}
function drawLevel2(){
    if(!gameStarted || gameOver) return;
    animTime2 += 0.15;
    ctx.clearRect(0,0,W,H);
    ctx.fillStyle = "#4A7F25";
    ctx.fillRect(0,0,W,H);
    holes.forEach(h => drawMound(h.x, h.y));
    if (currentHole !== -1 && !gameOver) {
        const h = holes[currentHole];
        drawCharacter(h.x, h.y, animTime2);
    }
}
// 第二关点击
canvas.addEventListener("click", (e) => {
    if(nowLevel !== 2) return;
    if (!gameStarted || gameOver || currentHole === -1) return;
    const rect = canvas.getBoundingClientRect();
    const mx = e.clientX - rect.left;
    const my = e.clientY - rect.top;
    const h = holes[currentHole];
    const dx = Math.abs(mx - h.x);
    const dy = Math.abs(my - h.y);
    if (dx < 40 && dy < 40) {
        score2++;
        hitSound.play().catch(() => {});
        tip.innerText = "小黑妞被你击倒了，真棒！";
        currentHole = -1;
        if (score2 >= NEED_HIT2) {
            level2Win();
        }
    }
});
 
// ==============================================
// 第三关：推箱子 变量与逻辑
// ==============================================
const size3 = 60;
let map = [
    [1,1,1,1,1,1,1,1,1,1],
    [1,0,0,1,0,0,0,0,3,1],
    [1,0,0,1,0,1,0,0,0,1],
    [1,3,0,0,0,1,0,0,0,1],
    [1,0,0,0,0,0,0,1,0,1],
    [1,0,1,0,3,0,0,1,0,1],
    [1,0,1,0,0,0,0,0,3,1],
    [1,3,0,0,0,1,0,0,0,1],
    [1,0,0,0,3,0,0,0,0,1],
    [1,1,1,1,1,1,1,1,1,1]
];
let boxPos = [
    {x:2,y:2},{x:7,y:3},{x:1,y:5},
    {x:8,y:4},{x:3,y:7},{x:6,y:6}
];
const originalMap = JSON.parse(JSON.stringify(map));
const originalBox = JSON.parse(JSON.stringify(boxPos));
let px = 1, py = 1;
const totalBoxes = 6;
let timeLeft3 = 40;
let lastOk = 0;
let animTime3 = 0;
 
function isTarget(x,y){ return map[y][x] === 3; }
function countOkBox(){
    let cnt = 0;
    for(let b of boxPos) if(isTarget(b.x,b.y)) cnt++;
    return cnt;
}
function startLevel3(){
    gameStarted = true;
    gameOver = false;
    startBtn.style.display = "none";
    map = JSON.parse(JSON.stringify(originalMap));
    boxPos = JSON.parse(JSON.stringify(originalBox));
    px = 1; py = 1;
    timeLeft3 = 40;
    lastOk = 0;
    animTime3 = 0;
    tip.innerText = `剩余时间：${timeLeft3} 秒`;
    timer = setInterval(() => {
        timeLeft3--;
        tip.innerText = `剩余时间：${timeLeft3} 秒`;
        if (timeLeft3 <= 0) level3Fail("时间到！游戏失败！");
    }, 1000);
}
function level3Fail(msg){
    clearInterval(timer);
    gameOver = true;
    tip.innerText = msg;
    loseSound.play().catch(()=>{});
    setTimeout(()=>{
        resetAllState();
        tip.innerText = "点击重新开始 第三关：推箱子";
        startBtn.style.display = "block";
    },1200);
}
function level3Win(){
    clearInterval(timer);
    gameOver = true;
    tip.innerText = "恭喜！三关全部闯关成功！";
    winSound.play().catch(()=>{});
}
function drawLevel3(){
    if(!gameStarted || gameOver) return;
    animTime3 += 0.15;
    ctx.clearRect(0,0,W,H);
    let ok = countOkBox();
    // 地图
    for (let y=0;y<10;y++) {
        for (let x=0;x<10;x++) {
            let cell = map[y][x];
            let gx = x * size3;
            let gy = y * size3;
            if(cell === 1){
                ctx.fillStyle = "#5A5A5A";
                ctx.fillRect(gx, gy, size3-2, size3-2);
            }else{
                ctx.fillStyle = "#4A7F25";
                ctx.fillRect(gx, gy, size3-2, size3-2);
                let grassPhase = animTime3 + x*0.5 + y*0.5;
                let wave = Math.sin(grassPhase)*2;
                let jump = Math.sin(grassPhase*1.7)*1.5;
                ctx.fillStyle = "#6aad37";
                for(let i=0;i<6;i++){
                    let sx = gx + 8 + i*8;
                    let sy = gy + size3 - 12 + jump;
                    ctx.beginPath();
                    ctx.moveTo(sx + wave, sy);
                    ctx.lineTo(sx + 2 + wave, sy);
                    ctx.lineTo(sx + 1, sy - 8);
                    ctx.closePath();
                    ctx.fill();
                }
            }
            if(cell === 3){
                let cx = gx + size3/2;
                let cy = gy + size3/2;
                ctx.fillStyle = "#FFCC00";
                ctx.beginPath();
                ctx.arc(cx, cy, 16, 0, Math.PI*2);
                ctx.fill();
                ctx.fillStyle = "#000";
                ctx.font = "bold 18px Arial";
                ctx.textAlign = "center";
                ctx.textBaseline = "middle";
                ctx.fillText("$", cx, cy);
            }
        }
    }
    // 箱子
    for(let b of boxPos){
        let gx = b.x * size3;
        let gy = b.y * size3;
        ctx.fillStyle = "#A16B35";
        ctx.fillRect(gx+10, gy+10, size3-20, size3-20);
        ctx.fillStyle = "#7A4A20";
        for(let i=0;i<4;i++){
            ctx.fillRect(gx+10, gy+18+i*8, size3-20, 2);
        }
        ctx.strokeStyle = "#5D3917";
        ctx.lineWidth = 2;
        ctx.strokeRect(gx+10, gy+10, size3-20, size3-20);
    }
    if (ok > lastOk) {
        tip.innerText = "真棒！箱子成功归位";
        goodSound.play().catch(()=>{});
        lastOk = ok;
    }
    // 人物
    let baseX = px * size3 + size3 / 2;
    let baseY = py * size3 + size3 / 2;
    let jump = Math.sin(animTime3) * 3;
    let cx = baseX;
    let cy = baseY + jump;
    let legWave = Math.sin(animTime3 * 2) * 3;
    ctx.fillStyle = "#1A1107";
    ctx.fillRect(cx - 10, cy - 26, 20, 20);
    ctx.fillStyle = "#000000";
    for(let i=0;i<7;i++){
        let w = i%2==0 ? 3 : 2;
        ctx.fillRect(cx - 10 + i*3, cy - 28, w, 6);
    }
    ctx.fillStyle = "#1A1107";
    ctx.fillRect(cx - 7, cy - 6, 14, 16);
    ctx.fillRect(cx - 11, cy - 4, 4, 10);
    ctx.fillRect(cx + 7, cy - 4, 4, 10);
    ctx.fillStyle = "#2d882d";
    for(let i=0;i<9;i++){
        let x = cx - 16 + i*4;
        ctx.beginPath();
        ctx.moveTo(x, cy+8);
        ctx.lineTo(x+2, cy+8);
        ctx.lineTo(x+1, cy+18);
        ctx.closePath();
        ctx.fill();
    }
    ctx.fillStyle = "#0F0701";
    ctx.fillRect(cx - 5 + legWave, cy + 18, 4, 10);
    ctx.fillRect(cx + 1 - legWave, cy + 18, 4, 10);
    ctx.fillStyle = "#8B5A2B";
    ctx.beginPath();
    ctx.moveTo(cx - 16, cy - 26);
    ctx.lineTo(cx + 16, cy - 26);
    ctx.lineTo(cx + 12, cy - 32);
    ctx.lineTo(cx - 12, cy - 32);
    ctx.closePath();
    ctx.fill();
    ctx.fillStyle = "#FF9A00";
    ctx.fillRect(cx-1, cy-32, 2, 6);
    ctx.fillStyle = "#000";
    ctx.fillRect(cx - 8, cy - 20, 6, 5);
    ctx.fillRect(cx + 2, cy - 20, 6, 5);
    ctx.fillRect(cx - 2, cy - 19, 4, 1);
    ctx.fillStyle = "#fff";
    ctx.fillRect(cx-6, cy-19, 2, 2);
    ctx.fillRect(cx+4, cy-19, 2, 2);
    ctx.fillStyle = "#0A0500";
    ctx.fillRect(cx-1, cy-15, 2, 3);
    ctx.fillStyle = "#000";
    ctx.fillRect(cx-3, cy-11, 6, 2);
 
    if (ok >= totalBoxes) {
        level3Win();
        return;
    }
}
// 第三关键盘移动
document.addEventListener("keydown", e => {
    if(nowLevel !== 3) return;
    if (!gameStarted || gameOver) return;
    let nx = px, ny = py;
    if (e.key === "ArrowUp") ny--;
    if (e.key === "ArrowDown") ny++;
    if (e.key === "ArrowLeft") nx--;
    if (e.key === "ArrowRight") nx++;
    if (map[ny][nx] === 1) return;
    let hitBoxIndex = -1;
    for(let i=0;i<boxPos.length;i++){
        if(boxPos[i].x === nx && boxPos[i].y === ny){
            hitBoxIndex = i; break;
        }
    }
    if(hitBoxIndex !== -1){
        let boxNextX = nx + (nx - px);
        let boxNextY = ny + (ny - py);
        if(map[boxNextY][boxNextX] === 1) return;
        let hasOtherBox = false;
        for(let b of boxPos){
            if(b.x === boxNextX && b.y === boxNextY){ hasOtherBox = true; break; }
        }
        if(hasOtherBox) return;
        boxPos[hitBoxIndex].x = boxNextX;
        boxPos[hitBoxIndex].y = boxNextY;
    }
    if (px !== nx || py !== ny) {
        px = nx;
        py = ny;
        moveSound.currentTime = 0;
        moveSound.play().catch(()=>{});
    }
});
 
// ==============================================
// 全局开始按钮 & 主循环
// ==============================================
startBtn.onclick = function(){
    if(gameStarted) return;
    if(nowLevel === 1){
        startLevel1();
    }else if(nowLevel === 2){
        startLevel2();
    }else if(nowLevel === 3){
        startLevel3();
    }
};
 
function mainLoop(){
    // 根据当前关卡渲染
    if(nowLevel === 1){
        drawLevel1();
    }else if(nowLevel === 2){
        drawLevel2();
    }else if(nowLevel === 3){
        drawLevel3();
    }
    requestAnimationFrame(mainLoop);
}
mainLoop();
</script>
</body>
</html>
