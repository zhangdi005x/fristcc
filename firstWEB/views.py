from django.shortcuts import render
from django.http import JsonResponse, HttpResponse
from django.utils.decorators import method_decorator
from django.views import View
from pyarrow import json
import json
import hashlib
from django.http import JsonResponse
from django.views.decorators.csrf import csrf_exempt
from django.views.decorators.http import require_http_methods, require_POST
from django.db import connection
import logging
import json
import random
import string
import time
from django.http import JsonResponse
from django.views.decorators.csrf import csrf_exempt
from django.views.decorators.http import require_http_methods
from django.core.mail import send_mail
from django.conf import settings
import logging
import redis
from datetime import datetime, timedelta
import re

from tongji import yonghuzs as yh
from tongji import ppg as ppgg
from model import shuimian_api  as modelsleeping

import random

# 辅助函数：给所有响应添加CORS头
def cors_json_response(data, status=200, request_origin=None):
    """创建带CORS跨域头的JsonResponse"""
    response = JsonResponse(data, status=status)

    # 生产环境建议改为具体域名，如："http://c699cbac.natappfree.cc"
    # 开发测试可用 "*"
    allow_origin = request_origin if request_origin else "*"
    response["Access-Control-Allow-Origin"] = allow_origin
    response["Access-Control-Allow-Methods"] = "POST, OPTIONS"
    response["Access-Control-Allow-Headers"] = "Content-Type, X-Requested-With, X-CSRFToken, Authorization"
    response["Access-Control-Allow-Credentials"] = "true"  # 如果需要携带cookie/session
    response["Access-Control-Max-Age"] = "86400"  # 预检缓存24小时，减少OPTIONS请求次数
    return response


def rppg(request):

    return render(request,'rppg.html')

def yh(request):
    return render(request,'yh.html')

def yh2(request):
    return render(request,'yh2.html')

def ppg(request):
    return render(request, 'ppg3.html')

def souye(request):
    return render(request, 'souye.html')

def model(request):
    return render(request, 'model.html')

def denglu(request):
    return render(request, 'denglu.html')

def denglu2(request):
    return render(request, 'denglu2.html')

def denglu3(request):
    return render(request, 'denglu3.html')

def ppg_setting(request):
    return render(request, 'ppg_setting.html')

def ppg_datareading(request):
    return render(request, 'ppg_datareading.html')

# 比赛新增加内容
def ppg_cuanko(request):
    return render(request,'ppg_datasetting_cuanko.html')
def readdata_cuano(request):
    return render(request,'ppg_datareading2.html')

"""登录界面的查询数据功能"""
# 配置日志
logger = logging.getLogger(__name__)

@csrf_exempt
@require_http_methods(["POST"])
def denglu_cha(request):
    """
    温泉生理信号采集系统 - 用户登录验证接口
    查询用户信息并返回权限(power)字段，前端根据power值跳转不同界面
    """

    try:
        # 记录请求开始
        logger.info("收到登录请求")

        # 解析请求体中的JSON数据
        try:
            data = json.loads(request.body.decode('utf-8'))
            username = data.get('username', '').strip()
            password = data.get('password', '').strip()

            logger.info(f"登录尝试 - 用户名: {username}, 密码长度: {len(password)}")

        except json.JSONDecodeError as e:
            logger.error(f"JSON解析错误: {e}")
            return JsonResponse({
                'success': False,
                'message': '请求数据格式错误，请检查JSON格式',
                'error_code': 4001
            }, status=400)

        # 验证必填字段
        if not username or not password:
            logger.warning(f"缺少必填字段 - 用户名: {username}")
            return JsonResponse({
                'success': False,
                'message': '用户名和密码不能为空',
                'error_code': 4002
            }, status=400)

        # 连接MySQL数据库，查询用户
        try:
            with connection.cursor() as cursor:
                # 查询用户是否存在，包括power字段
                sql = """
                    SELECT id, username, password, email, power
                    FROM bishe.denglu
                    WHERE username = %s
                """

                cursor.execute(sql, [username])
                user = cursor.fetchone()

                logger.info(f"数据库查询结果: {user}")

                if user:
                    # 根据实际返回的字段数解包
                    # 现在有5个字段：id, username, password, email, power
                    if len(user) == 5:
                        user_id, db_username, db_password, email, power = user
                    else:
                        # 如果表结构没有power字段，使用默认值0
                        user_id, db_username, db_password, email = user[:4]
                        power = 0
                        logger.warning(f"表结构缺少power字段，使用默认值0 - 用户名: {username}")

                    # 密码验证
                    if password == db_password:
                        # 密码正确，登录成功
                        # 更新最后登录时间（可选）
                        try:
                            update_sql = "UPDATE bishe.denglu SET last_login = NOW() WHERE id = %s"
                            cursor.execute(update_sql, [user_id])
                        except Exception as update_error:
                            logger.error(f"更新最后登录时间失败: {update_error}")
                            # 不阻止登录，仅记录错误

                        # 记录登录成功
                        logger.info(f"用户登录成功 - 用户ID: {user_id}, 用户名: {username}, 权限: {power}")
                        # 返回成功响应，包含power字段
                        return JsonResponse({
                            'success': True,
                            'message': '登录成功',
                            'user': {
                                'id': user_id,
                                'username': db_username,
                                'email': email or '',
                                'power': power  # 返回权限字段
                            },
                            'token': generate_token(user_id, username),  # 可选：生成认证令牌
                            'power': power  # 单独返回power字段，方便前端使用
                        })
                    else:
                        # 密码错误
                        logger.warning(f"密码错误 - 用户名: {username}")
                        return JsonResponse({
                            'success': False,
                            'message': '用户名或密码错误',
                            'error_code': 4004
                        }, status=401)
                else:
                    # 用户不存在
                    logger.warning(f"用户不存在 - 用户名: {username}")
                    return JsonResponse({
                        'success': False,
                        'message': '用户名或密码错误',
                        'error_code': 4005
                    }, status=401)

        except Exception as db_error:
            logger.error(f"数据库查询错误: {db_error}")
            return JsonResponse({
                'success': False,
                'message': '服务器内部错误，请稍后重试',
                'error_code': 5001
            }, status=500)

    except Exception as e:
        # 捕获未预期的异常
        logger.error(f"登录处理异常: {e}")
        return JsonResponse({
            'success': False,
            'message': '服务器内部错误，请稍后重试',
            'error_code': 5000
        }, status=500)



def generate_token(user_id, username):
    """
    生成简单的认证令牌（示例函数，实际项目中应使用更安全的方法）
    """
    import time
    import base64

    # 组合令牌数据
    token_data = f"{user_id}:{username}:{int(time.time())}"

    # 简单编码
    token = base64.b64encode(token_data.encode('utf-8')).decode('utf-8')

    return token

# 可选：用于密码加密的函数（实际项目中应使用）
def hash_password(password):
    """
    密码哈希函数（示例）
    """
    # 使用SHA256加盐哈希
    salt = "hotspring_salt"  # 实际项目中应从配置中获取
    hash_obj = hashlib.sha256(f"{password}{salt}".encode('utf-8'))
    return hash_obj.hexdigest()


@csrf_exempt
@require_http_methods(["POST"])
def register(request):
    """
    用户注册接口 - 简化版（无需验证码）
    接收用户名、密码、邮箱，（用户权限）直接插入到数据库
    """
    try:
        # 解析请求体
        data = json.loads(request.body.decode('utf-8'))
        username = data.get('username', '').strip()
        password = data.get('password', '').strip()
        email = data.get('email', '').strip()

        logger.info(f"注册请求 - 用户名: {username}, 邮箱: {email}")

        # 验证必填字段
        if not username or not password or not email:
            return JsonResponse({
                'success': False,
                'message': '用户名、密码和邮箱不能为空',
                'error_code': 4001
            }, status=400)

        # 验证用户名格式（3-20个字符，字母、数字、下划线）
        if len(username) < 3 or len(username) > 20:
            return JsonResponse({
                'success': False,
                'message': '用户名长度需在3-20个字符之间',
                'error_code': 4002
            }, status=400)

        if not re.match(r'^[a-zA-Z0-9_]+$', username):
            return JsonResponse({
                'success': False,
                'message': '用户名只能包含字母、数字和下划线',
                'error_code': 4003
            }, status=400)

        # 验证密码格式（至少6个字符）
        if len(password) < 6:
            return JsonResponse({
                'success': False,
                'message': '密码长度至少为6个字符',
                'error_code': 4004
            }, status=400)

        # 验证邮箱格式
        email_pattern = r'^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$'
        if not re.match(email_pattern, email):
            return JsonResponse({
                'success': False,
                'message': '邮箱格式不正确',
                'error_code': 4005
            }, status=400)

        # 连接MySQL数据库
        try:
            with connection.cursor() as cursor:
                # 检查用户名是否已存在
                check_username_sql = "SELECT id FROM bishe.denglu WHERE username = %s"
                cursor.execute(check_username_sql, [username])
                if cursor.fetchone():
                    return JsonResponse({
                        'success': False,
                        'message': '用户名已存在',
                        'error_code': 4006
                    }, status=400)

                # 检查邮箱是否已存在
                check_email_sql = "SELECT id FROM bishe.denglu WHERE email = %s"
                cursor.execute(check_email_sql, [email])
                if cursor.fetchone():
                    return JsonResponse({
                        'success': False,
                        'message': '邮箱已被注册',
                        'error_code': 4007
                    }, status=400)

                # 插入新用户
                # 根据您的表结构，可能有以下字段：id, username, password, email
                # 如果有created_at字段，可以使用NOW()函数

                # 获取当前时间戳
                from datetime import datetime
                current_time = datetime.now().strftime('%Y-%m-%d %H:%M:%S')

                # 方法1：如果表有created_at字段
                try:
                    insert_sql = """
                                 INSERT INTO bishe.denglu (username, password, email, created_at,power)
                                 VALUES (%s, %s, %s, %s,0) \
                                 """
                    cursor.execute(insert_sql, [username, password, email, current_time])
                except Exception as insert_error:
                    # 如果created_at字段不存在，尝试另一种插入方式
                    logger.warning(f"使用created_at字段插入失败，尝试其他方式: {insert_error}")

                    # 方法2：如果表没有created_at字段
                    try:
                        insert_sql = """
                                     INSERT INTO bishe.denglu (username, password, email)
                                     VALUES (%s, %s, %s) \
                                     """
                        cursor.execute(insert_sql, [username, password, email])
                    except Exception as simple_insert_error:
                        logger.error(f"简单插入也失败: {simple_insert_error}")
                        return JsonResponse({
                            'success': False,
                            'message': '数据库插入失败，请检查表结构',
                            'error_code': 5001
                        }, status=500)

                # 获取新插入的用户ID
                user_id = cursor.lastrowid

                logger.info(f"用户注册成功 - 用户ID: {user_id}, 用户名: {username}, 邮箱: {email}")

                # 返回成功响应
                return JsonResponse({
                    'success': True,
                    'message': '注册成功',
                    'user': {
                        'id': user_id,
                        'username': username,
                        'email': email
                    }
                })

        except Exception as db_error:
            logger.error(f"数据库操作失败: {db_error}")
            return JsonResponse({
                'success': False,
                'message': '数据库操作失败，请稍后重试',
                'error_code': 5002
            }, status=500)

    except json.JSONDecodeError as e:
        logger.error(f"JSON解析错误: {e}")
        return JsonResponse({
            'success': False,
            'message': '请求数据格式错误',
            'error_code': 4000
        }, status=400)
    except Exception as e:
        logger.error(f"注册处理异常: {e}")
        return JsonResponse({
            'success': False,
            'message': '服务器内部错误，请稍后重试',
            'error_code': 5000
        }, status=500)


"""""发送邮件部分 """
# 配置日志
logger = logging.getLogger(__name__)

# Redis连接（用于存储验证码，如果没装redis可以用字典缓存）
try:
    r = redis.Redis(host='localhost', port=6379, db=0, decode_responses=True)
    r.ping()  # 测试连接
    logger.info("Redis连接成功")
except redis.ConnectionError:
    logger.warning("Redis连接失败，将使用内存缓存")
    r = None  # 如果Redis不可用，使用字典缓存

# 内存缓存（当Redis不可用时使用）
memory_cache = {}

@csrf_exempt
@require_http_methods(["POST"])
def send_verification_code(request):
    """
    发送邮箱验证码接口
    接收前端传递的邮箱，生成6位随机数字验证码，发送到邮箱
    """
    try:
        # 解析请求体
        data = json.loads(request.body.decode('utf-8'))
        email = data.get('email', '').strip()

        logger.info(f"收到验证码请求，邮箱: {email}")

        # 验证邮箱格式
        if not email:
            return JsonResponse({
                'success': False,
                'message': '邮箱地址不能为空',
                'error_code': 4001
            }, status=400)

        # 简单邮箱格式验证
        if '@' not in email or '.' not in email:
            return JsonResponse({
                'success': False,
                'message': '邮箱格式不正确',
                'error_code': 4002
            }, status=400)

        # 检查发送频率限制（防止滥用）
        if not check_rate_limit(email):
            return JsonResponse({
                'success': False,
                'message': '发送验证码过于频繁，请稍后再试',
                'error_code': 4003
            }, status=400)

        # 生成6位随机数字验证码
        verification_code = generate_verification_code(6)
        logger.info(f"生成验证码: {verification_code}, 邮箱: {email}")

        # 发送邮件
        if send_verification_email(email, verification_code):
            # 存储验证码到缓存（5分钟有效）
            save_verification_code(email, verification_code)

            # 记录发送时间
            record_send_time(email)

            logger.info(f"验证码邮件发送成功，邮箱: {email}")

            # 返回验证码（实际生产环境中不应该返回，这里为演示返回）
            return JsonResponse({
                'success': True,
                'message': '验证码已发送到您的邮箱，请注意查收',
                'code': verification_code,  # 实际生产环境中不应该返回
                'expires_in': 300  # 过期时间（秒）
            })
        else:
            logger.error(f"验证码邮件发送失败，邮箱: {email}")
            return JsonResponse({
                'success': False,
                'message': '邮件发送失败，请检查邮箱地址或稍后重试',
                'error_code': 5001
            }, status=500)

    except json.JSONDecodeError as e:
        logger.error(f"JSON解析错误: {e}")
        return JsonResponse({
            'success': False,
            'message': '请求数据格式错误',
            'error_code': 4000
        }, status=400)
    except Exception as e:
        logger.error(f"发送验证码异常: {e}")
        return JsonResponse({
            'success': False,
            'message': '服务器内部错误，请稍后重试',
            'error_code': 5000
        }, status=500)


def generate_verification_code(length=6):
    """
    生成指定长度的数字验证码
    """
    # 生成纯数字验证码
    digits = string.digits
    return ''.join(random.choice(digits) for _ in range(length))


def send_verification_email(email, verification_code):
    """
    发送验证码邮件
    """
    try:
        # 邮件主题
        subject = '生理信号采集系统 - 邮箱验证码'

        # 邮件内容
        message = f"""
尊敬的用户：

感谢您注册生理信号采集系统！

您的验证码是：{verification_code}
验证码有效期为5分钟，请尽快使用。

如果这不是您本人的操作，请忽略此邮件。

生理信号采集系统团队
{datetime.now().strftime('%Y-%m-%d %H:%M:%S')}
        """

        # HTML格式的邮件内容
        html_message = f"""
<!DOCTYPE html>
<html>
<head>
    <meta charset="utf-8">
    <style>
        body {{ font-family: Arial, sans-serif; line-height: 1.6; color: #333; }}
        .container {{ max-width: 600px; margin: 0 auto; padding: 20px; }}
        .header {{ background: linear-gradient(135deg, #4a90e2, #2c5aa0); color: white; padding: 20px; text-align: center; border-radius: 10px 10px 0 0; }}
        .content {{ background: #f9f9f9; padding: 30px; border-radius: 0 0 10px 10px; }}
        .code {{ 
            display: inline-block; 
            background: #4a90e2; 
            color: white; 
            font-size: 24px; 
            font-weight: bold; 
            padding: 10px 20px; 
            border-radius: 5px; 
            margin: 20px 0; 
            letter-spacing: 5px;
        }}
        .footer {{ margin-top: 30px; padding-top: 20px; border-top: 1px solid #ddd; color: #777; font-size: 12px; }}
        .hot-spring {{ color: #ff9966; font-size: 20px; }}
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1><span class="hot-spring">♨</span> 温泉生理信号采集系统</h1>
        </div>
        <div class="content">
            <h2>邮箱验证码</h2>
            <p>尊敬的用户，您好！</p>
            <p>感谢您注册生理信号采集系统。</p>
            <p>您的验证码是：</p>
            <div class="code">{verification_code}</div>
            <p>该验证码将在 <strong>5分钟</strong> 后失效，请尽快完成验证。</p>
            <p>如果这不是您本人的操作，请忽略此邮件。</p>
        </div>
        <div class="footer">
            <p>生理信号采集系统团队</p>
            <p>{datetime.now().strftime('%Y年%m月%d日 %H:%M:%S')}</p>
        </div>
    </div>
</body>
</html>
        """

        # 发件人（从settings中获取）
        from_email = getattr(settings, 'DEFAULT_FROM_EMAIL', 'hotspring-system@example.com')

        # 收件人列表
        recipient_list = [email]

        # 发送邮件
        send_mail(
            subject=subject,
            message=message,
            from_email=from_email,
            recipient_list=recipient_list,
            html_message=html_message,  # 发送HTML格式邮件
            fail_silently=False,  # 发送失败时抛出异常
        )

        return True

    except Exception as e:
        logger.error(f"发送邮件失败: {e}")
        return False


def save_verification_code(email, verification_code, expires_in=300):
    """
    存储验证码到缓存
    """
    try:
        cache_key = f"verification_code:{email}"

        if r:  # 使用Redis
            r.setex(cache_key, expires_in, verification_code)
        else:  # 使用内存缓存
            # 记录存储时间
            memory_cache[cache_key] = {
                'code': verification_code,
                'timestamp': time.time(),
                'expires_in': expires_in
            }

        logger.debug(f"验证码已存储，邮箱: {email}, 缓存键: {cache_key}")
        return True
    except Exception as e:
        logger.error(f"存储验证码失败: {e}")
        return False


def get_verification_code(email):
    """
    从缓存获取验证码
    """
    try:
        cache_key = f"verification_code:{email}"

        if r:  # 使用Redis
            code = r.get(cache_key)
            return code
        else:  # 使用内存缓存
            if cache_key in memory_cache:
                cache_data = memory_cache[cache_key]
                # 检查是否过期
                if time.time() - cache_data['timestamp'] < cache_data['expires_in']:
                    return cache_data['code']
                else:
                    # 已过期，删除
                    del memory_cache[cache_key]
                    return None
            return None
    except Exception as e:
        logger.error(f"获取验证码失败: {e}")
        return None


def check_rate_limit(email, limit_seconds=60):
    """
    检查发送频率限制
    同一邮箱60秒内只能发送一次
    """
    try:
        rate_key = f"rate_limit:{email}"

        if r:  # 使用Redis
            if r.exists(rate_key):
                return False
            r.setex(rate_key, limit_seconds, 1)
            return True
        else:  # 使用内存缓存
            if rate_key in memory_cache:
                # 检查是否超过限制时间
                cache_data = memory_cache.get(f"{rate_key}_time")
                if cache_data and time.time() - cache_data < limit_seconds:
                    return False
            memory_cache[rate_key] = 1
            memory_cache[f"{rate_key}_time"] = time.time()
            return True
    except Exception as e:
        logger.error(f"检查频率限制失败: {e}")
        return True  # 出错时允许发送


def record_send_time(email):
    """
    记录验证码发送时间
    """
    try:
        time_key = f"last_send_time:{email}"
        current_time = time.time()

        if r:  # 使用Redis
            r.set(time_key, current_time)
        else:  # 使用内存缓存
            memory_cache[time_key] = current_time

    except Exception as e:
        logger.error(f"记录发送时间失败: {e}")


def verify_code(email, input_code):
    """
    验证输入的验证码是否正确
    """
    try:
        stored_code = get_verification_code(email)

        if not stored_code:
            logger.warning(f"验证码不存在或已过期，邮箱: {email}")
            return False

        if stored_code == input_code:
            logger.info(f"验证码验证成功，邮箱: {email}")

            # 验证成功后删除验证码
            delete_verification_code(email)
            return True
        else:
            logger.warning(f"验证码不匹配，邮箱: {email}, 输入: {input_code}, 存储: {stored_code}")
            return False

    except Exception as e:
        logger.error(f"验证验证码失败: {e}")
        return False


def delete_verification_code(email):
    """
    删除验证码
    """
    try:
        cache_key = f"verification_code:{email}"

        if r:  # 使用Redis
            r.delete(cache_key)
        else:  # 使用内存缓存
            if cache_key in memory_cache:
                del memory_cache[cache_key]

    except Exception as e:
        logger.error(f"删除验证码失败: {e}")

"""""登录注册部分   完"""
"""用户2 界面的接口函数部分"""
@csrf_exempt
@require_http_methods(["POST"])
def yh2_cha(request):
    """
    生理信号采集系统 - 用户体检报告中心
    接口功能：根据用户名查询用户基本信息（适配体检报告页面）
    请求方式：POST
    请求参数：JSON格式 { "username": "用户名" }
    返回格式：JSON
    """

    try:
        # 记录请求开始
        logger.info("=== 开始处理用户信息查询请求 ===")

        # 解析请求体中的JSON数据
        try:
            # 处理空请求体
            if not request.body:
                raise json.JSONDecodeError("请求体为空", "", 0)

            data = json.loads(request.body.decode('utf-8'))
            username = data.get('username', '').strip()
            logger.info(f"解析到请求参数 - username: {username}")

        except json.JSONDecodeError as e:
            logger.error(f"JSON解析错误: {str(e)}")
            return JsonResponse({
                'success': False,
                'message': '请求数据格式错误，请检查JSON格式',
                'error_code': 4001
            }, status=400)

        # 验证必填字段
        if not username:
            logger.warning("缺少必填字段：用户名不能为空")
            return JsonResponse({
                'success': False,
                'message': '用户名不能为空',
                'error_code': 4002
            }, status=400)

        # 连接MySQL数据库，查询用户
        try:
            with connection.cursor() as cursor:
                # 查询用户是否存在
                sql = """
                      SELECT id, username, name, email
                      FROM bishe.denglu
                      WHERE username = %s LIMIT 1 \
                      """

                cursor.execute(sql, [username])
                user = cursor.fetchone()

                logger.info(f"数据库查询结果: {user}")

                if user:
                    # 解包查询结果（确保兼容不同的返回格式）
                    user_id = user[0] if len(user) >= 1 else None
                    db_username = user[1] if len(user) >= 2 else ''
                    db_name = user[2] if len(user) >= 3 else db_username  # 优先使用name字段，无则用username
                    email = user[3] if len(user) >= 4 else ''

                    # 构造返回数据（适配前端直接使用）
                    response_data = {
                        'success': True,
                        'message': '用户信息查询成功',
                        'username': db_username,  # 前端直接读取的字段
                        'name': db_name,  # 姓名
                        'email': email,  # 邮箱
                        'id': user_id,  # 用户ID
                        'token': generate_token(user_id, db_username)  # 可选：认证令牌
                    }

                    logger.info(f"用户 {db_username} 信息查询成功，返回数据: {response_data}")
                    return JsonResponse(response_data, status=200)
                else:
                    # 用户不存在
                    logger.warning(f"用户名 {username} 不存在于数据库中")
                    return JsonResponse({
                        'success': False,
                        'message': f'用户名 {username} 不存在',
                        'error_code': 4003
                    }, status=404)

        except Exception as db_error:
            logger.error(f"数据库查询错误: {str(db_error)}", exc_info=True)
            return JsonResponse({
                'success': False,
                'message': '数据库查询失败，请稍后重试',
                'error_code': 5001
            }, status=500)

    except Exception as e:
        # 捕获未预期的异常
        logger.error(f"用户信息查询处理异常: {str(e)}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': '服务器内部错误，请稍后重试',
            'error_code': 5000
        }, status=500)


"""用户2 界面的接口函数部分 完"""
"""用户一 界面接口函数部分 开始"""

def safe_float(value, default=None, min_val=None, max_val=None):
    """安全转换为浮点数"""
    try:
        if value is None or value == '':
            return default
        num = float(value)
        if min_val is not None and num < min_val:
            return min_val
        if max_val is not None and num > max_val:
            return max_val
        return num
    except (ValueError, TypeError):
        return default


def safe_int(value, default=None, min_val=None, max_val=None):
    """安全转换为整数"""
    try:
        if value is None or value == '':
            return default
        num = int(value)
        if min_val is not None and num < min_val:
            return min_val
        if max_val is not None and num > max_val:
            return max_val
        return num
    except (ValueError, TypeError):
        return default


def parse_request_params(request_body):
    """解析请求参数"""
    try:
        if not request_body:
            raise json.JSONDecodeError("请求体为空", "", 0)

        data = json.loads(request_body.decode('utf-8'))
        logger.info(f"原始请求参数: {data}")

        # 严格过滤空参数
        params = {
            'name': data.get('name', '').strip() if (data.get('name') and data.get('name').strip()) else '',
            'gender': data.get('gender', '').strip() if (data.get('gender') and data.get('gender').strip()) else '',
            'min_age': safe_int(data.get('min_age'), default=None, min_val=0, max_val=120),
            'max_age': safe_int(data.get('max_age'), default=None, min_val=0, max_val=120),
            'min_heart_rate': safe_float(data.get('min_heart_rate'), default=None, min_val=0),
            'max_heart_rate': safe_float(data.get('max_heart_rate'), default=None, min_val=0),
            'min_spo2': safe_float(data.get('min_spo2'), default=None, min_val=0, max_val=100),
            'max_spo2': safe_float(data.get('max_spo2'), default=None, min_val=0, max_val=100)
        }

        logger.info(f"清理后请求参数: {params}")
        return params

    except json.JSONDecodeError as e:
        logger.error(f"JSON解析错误: {str(e)}")
        raise ValueError("请求数据格式错误，请检查JSON格式")


def determine_record_status(heart_rate, spo2, age):
    """根据心率、血氧和年龄判断记录状态"""
    if heart_rate is None or spo2 is None or age is None or not isinstance(age, int):
        return "未知"

    if age >= 18:
        heart_rate_normal_min = 60
        heart_rate_normal_max = 100
        heart_rate_warning_min = 50
        heart_rate_warning_max = 120
    else:
        heart_rate_normal_min = 70
        heart_rate_normal_max = 110
        heart_rate_warning_min = 60
        heart_rate_warning_max = 130

    spo2_normal_min = 95
    spo2_warning_min = 90
    status = "正常"

    # 心率判定
    if heart_rate < heart_rate_normal_min or heart_rate > heart_rate_normal_max:
        if heart_rate < heart_rate_warning_min or heart_rate > heart_rate_warning_max:
            status = "异常"
        elif status == "正常":
            status = "注意"

    # 血氧判定
    if spo2 < spo2_normal_min:
        if spo2 < spo2_warning_min:
            status = "异常"
        elif status == "正常":
            status = "注意"

    return status


def build_query_sql(params):
    """
    构建SQL查询语句（核心修复：简化SQL格式，避免语法错误）
    关键点：
    1. 单行拼接SQL，减少换行/缩进导致的解析错误
    2. 避免WHERE 1=1的冗余写法，直接根据条件判断是否加WHERE
    """
    # 基础SQL（单行写法，避免多行换行的语法问题）
    select_sql = "SELECT id, name, gender, age, average_heart_rate, average_spo2, create_time FROM ppg_record_index"

    # 存储查询条件和参数
    conditions = []
    query_params = []

    # 1. 姓名条件
    if params['name']:
        conditions.append("name LIKE %s")
        query_params.append(f"%{params['name']}%")

    # 2. 性别条件
    if params['gender'] in ['男', '女', '未知']:
        conditions.append("gender = %s")
        query_params.append(params['gender'])

    # 3. 年龄范围
    if params['min_age'] is not None:
        conditions.append("age >= %s")
        query_params.append(params['min_age'])
    if params['max_age'] is not None:
        conditions.append("age <= %s")
        query_params.append(params['max_age'])

    # 4. 心率范围
    if params['min_heart_rate'] is not None:
        conditions.append("average_heart_rate >= %s")
        query_params.append(params['min_heart_rate'])
    if params['max_heart_rate'] is not None:
        conditions.append("average_heart_rate <= %s")
        query_params.append(params['max_heart_rate'])

    # 5. 血氧范围
    if params['min_spo2'] is not None:
        conditions.append("average_spo2 >= %s")
        query_params.append(params['min_spo2'])
    if params['max_spo2'] is not None:
        conditions.append("average_spo2 <= %s")
        query_params.append(params['max_spo2'])

    # 拼接WHERE条件（核心修复：无条件时不加WHERE 1=1）
    final_sql = select_sql
    if conditions:
        final_sql += " WHERE " + " AND ".join(conditions)

    # 拼接排序（单行写法，避免换行）
    final_sql += " ORDER BY create_time DESC"

    # 调试日志：打印完整SQL（关键！方便定位语法错误）
    logger.info(f"最终生成的完整SQL: {final_sql}")
    logger.info(f"SQL参数列表: {query_params}")
    logger.info(f"占位符数量: {final_sql.count('%s')}, 参数数量: {len(query_params)}")

    return final_sql, query_params


def process_query_results(records):
    """处理查询结果（Python端格式化时间）"""
    processed_records = []

    for record in records:
        # 格式化时间
        create_time = record.get('create_time')
        check_time = create_time.strftime('%Y-%m-%d %H:%M:%S') if isinstance(create_time, datetime) else '--'

        # 空值处理
        gender = record.get('gender', '--') or '--'
        age = record.get('age', '--') or '--'
        heart_rate = record.get('average_heart_rate', '--') or '--'
        spo2 = record.get('average_spo2', '--') or '--'

        # 状态判断
        status = determine_record_status(
            record['average_heart_rate'],
            record['average_spo2'],
            record['age']
        )

        processed_records.append({
            'id': record['id'],
            'name': record['name'] or '--',
            'gender': gender,
            'age': age,
            'checkTime': check_time,
            'heartRate': heart_rate,
            'oxygen': spo2,
            'status': status
        })

    return processed_records


def calculate_statistics(records):
    """计算统计信息"""
    total_records = len(records)
    if total_records == 0:
        return {
            'totalRecords': 0,
            'abnormalRecords': 0,
            'warningRecords': 0,
            'normalRecords': 0
        }

    abnormal_count = len([r for r in records if r['status'] == '异常'])
    warning_count = len([r for r in records if r['status'] == '注意'])
    normal_count = len([r for r in records if r['status'] == '正常'])

    return {
        'totalRecords': total_records,
        'abnormalRecords': abnormal_count,
        'warningRecords': warning_count,
        'normalRecords': normal_count
    }

@csrf_exempt
@require_POST
def save_reading_record(request):
    """
    接收数据采集页面提交的记录，存入 ppg_record_index 表
    请求 JSON 示例：
    {
        "name": "测试用户",
        "gender": "男",
        "age": 25,
        "device_id": "SL2025001",
        "average_heart_rate": 72,
        "average_spo2": 98,
        "remark": "15min resting state measurement"
    }
    """
    try:
        data = json.loads(request.body.decode('utf-8'))

        # 必填校验
        required_fields = ['name', 'device_id']
        for field in required_fields:
            if not data.get(field):
                return JsonResponse({
                    'success': False,
                    'message': f'缺少必要字段：{field}'
                }, status=400)

        name = data.get('name', '').strip()
        gender = data.get('gender', '未知').strip()
        age = safe_int(data.get('age'), default=0, min_val=0, max_val=120)
        device_id = data.get('device_id', '').strip()
        avg_hr = safe_float(data.get('average_heart_rate'), default=0.0)
        avg_spo2 = safe_float(data.get('average_spo2'), default=0.0)
        remark = data.get('remark', '').strip()

        sql = """
            INSERT INTO ppg_record_index
            (name, gender, age, device_id, average_heart_rate, average_spo2, remark, create_time)
            VALUES (%s, %s, %s, %s, %s, %s, %s, NOW())
        """
        params = [name, gender, age, device_id, avg_hr, avg_spo2, remark]

        with connection.cursor() as cursor:
            cursor.execute(sql, params)
            record_id = cursor.lastrowid

        logger.info(f"新增检测记录成功，ID: {record_id}, 用户: {name}, 设备: {device_id}")

        return JsonResponse({
            'success': True,
            'message': '记录保存成功',
            'data': {'id': record_id}
        })

    except Exception as e:
        logger.error(f"保存检测记录失败: {e}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': f'保存失败：{str(e)[:200]}'
        }, status=500)

@csrf_exempt
def yh_chaall(request):
    """PPG记录查询接口（最终稳定版）"""
    try:
        logger.info("=== 开始处理PPG记录查询请求 ===")

        # 1. 解析参数
        try:
            query_params = parse_request_params(request.body)
        except ValueError as e:
            return JsonResponse({
                'success': False,
                'message': str(e),
                'error_code': 4001
            }, status=400)

        # 2. 构建SQL
        try:
            sql, query_params_list = build_query_sql(query_params)

            # 最终校验：占位符和参数数量一致
            placeholder_count = sql.count('%s')
            param_count = len(query_params_list)
            if placeholder_count != param_count:
                logger.error(f"参数不匹配！占位符{placeholder_count}个，参数{param_count}个")
                # 强制使用最简全量查询（无任何冗余）
                sql = "SELECT id, name, gender, age, average_heart_rate, average_spo2, create_time FROM ppg_record_index ORDER BY create_time DESC"
                query_params_list = []
                logger.info(f"重置后的SQL: {sql}")

            # 3. 执行SQL
            with connection.cursor() as cursor:
                cursor.execute(sql, query_params_list)
                # 获取列名
                columns = [col[0] for col in cursor.description]
                # 转换为字典列表
                raw_records = [dict(zip(columns, row)) for row in cursor.fetchall()]

            logger.info(f"查询到 {len(raw_records)} 条记录")

            # 4. 处理结果+统计
            processed_records = process_query_results(raw_records)
            statistics = calculate_statistics(processed_records)

            # 5. 返回结果
            return JsonResponse({
                'success': True,
                'message': '查询成功',
                'data': processed_records,
                'statistics': statistics
            }, status=200)

        except Exception as db_error:
            logger.error(f"数据库错误: {str(db_error)}", exc_info=True)
            return JsonResponse({
                'success': False,
                'message': f'数据库查询失败：{str(db_error)[:200]}',  # 只返回前200字符，避免过长
                'error_code': 5001
            }, status=500)

    except Exception as e:
        logger.error(f"接口异常: {str(e)}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': f'服务器内部错误：{str(e)[:200]}',
            'error_code': 5000
        }, status=500)

# 新增：获取单条记录详情接口
@csrf_exempt
def yh_cha_detail(request):
    """
    获取单条PPG记录详情
    请求方式：POST
    请求参数：{ "id": 记录ID }
    """
    try:
        if not request.body:
            return JsonResponse({
                'success': False,
                'message': '请求体不能为空',
                'error_code': 4001
            }, status=400)

        data = json.loads(request.body.decode('utf-8'))
        record_id = data.get('id')

        if not record_id:
            return JsonResponse({
                'success': False,
                'message': '记录ID不能为空',
                'error_code': 4002
            }, status=400)

        # 查询单条记录
        with connection.cursor() as cursor:
            sql = """
                  SELECT id, \
                         name, \
                         age, \
                         device_id, \
                         gender, \
                         remark, \
                         ppg_file_path, \
                         heart_rate_path, \
                         blood_oxygen_path, \
                         other_data_path, \
                         average_heart_rate, \
                         average_spo2, \
                         DATE_FORMAT(create_time, '%Y-%m-%d %H:%i:%s') as create_time
                  FROM ppg_record_index
                  WHERE id = %s \
                  """
            cursor.execute(sql, [record_id])
            row = cursor.fetchone()

            if not row:
                return JsonResponse({
                    'success': False,
                    'message': '记录不存在',
                    'error_code': 4041
                }, status=404)

            columns = [col[0] for col in cursor.description]
            record = dict(zip(columns, row))

            # 模拟信号质量和测试时长（实际项目中可从文件读取）
            import random
            signal_quality = random.randint(85, 98)
            test_duration = f"{random.randint(1, 10)}分{random.randint(0, 59)}秒"

            # 构建详情数据
            detail_data = {
                'id': record['id'],
                'name': record['name'],
                'age': record['age'],
                'checkTime': record['create_time'],
                'heartRate': record['average_heart_rate'],
                'oxygen': record['average_spo2'],
                'deviceId': record['device_id'],
                'gender': record['gender'],
                'remark': record['remark'],
                'testDuration': test_duration,
                'signalQuality': signal_quality,
                'testStatus': '完成',
                'ppgFilePath': record['ppg_file_path'],
                'heartRatePath': record['heart_rate_path'],
                'bloodOxygenPath': record['blood_oxygen_path'],
                # 生成模拟信号数据（实际项目中从文件读取）
                'signals': {
                    'ppg': [round(random.uniform(480, 520), 2) for _ in range(500)],
                    'heartRate': [
                        round(random.uniform(record['average_heart_rate'] - 5, record['average_heart_rate'] + 5), 1) for
                        _ in range(500)],
                    'oxygen': [round(random.uniform(record['average_spo2'] - 2, record['average_spo2']), 1) for _ in
                               range(500)]
                },
                'analysis': {
                    'signalQuality': '优秀' if signal_quality >= 95 else '良好' if signal_quality >= 90 else '一般',
                    'physiological': f"心率{record['average_heart_rate']}bpm，血氧饱和度{record['average_spo2']}%，{'' if (60 <= record['average_heart_rate'] <= 100 and record['average_spo2'] >= 95) else '略偏离'}正常范围",
                    'abnormalPoints': '未检测到异常波动点' if (60 <= record['average_heart_rate'] <= 100 and record[
                        'average_spo2'] >= 95) else '检测到生理指标异常波动',
                    'conclusion': '本次测试数据正常，生理指标符合健康标准' if (
                                60 <= record['average_heart_rate'] <= 100 and record[
                            'average_spo2'] >= 95) else '本次测试显示部分指标异常，需关注健康状况',
                    'suggestions': [
                        '保持当前生活习惯' if (60 <= record['average_heart_rate'] <= 100 and record[
                            'average_spo2'] >= 95) else '建议调整生活方式',
                        '建议每月进行一次常规检测' if (60 <= record['average_heart_rate'] <= 100 and record[
                            'average_spo2'] >= 95) else '建议1-2周后复查',
                        '注意保持充足睡眠和适量运动'
                    ]
                }
            }

            return JsonResponse({
                'success': True,
                'message': '查询成功',
                'data': detail_data
            }, status=200)

    except Exception as e:
        logger.error(f"获取记录详情错误: {str(e)}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': '服务器内部错误',
            'error_code': 5000
        }, status=500)

def yh_cha_boxing(request):
    return ppgg.get_waveform_data(request)

# 新增：删除信息接口
@require_POST
def yh_delete(request):
    """
    删除记录接口
    请求格式：POST /yh_delete
    Content-Type: application/json
    Body: {"id": 123}
    响应格式：
        成功：{"success": True, "message": "删除成功"}
        失败：{"success": False, "message": "记录不存在或删除失败"}
    """
    try:
        logger.info("=== 开始处理记录删除请求 ===")

        # 1. 解析请求参数
        try:
            # 解析JSON请求体
            body_data = json.loads(request.body)
            record_id = body_data.get('id')
        except json.JSONDecodeError:
            logger.error("请求体JSON解析失败")
            return JsonResponse({
                'success': False,
                'message': '请求参数格式错误，应为有效的JSON',
                'error_code': 4001
            }, status=400)
        except Exception as e:
            logger.error(f"解析请求参数时发生未知错误: {str(e)}")
            return JsonResponse({
                'success': False,
                'message': f'参数解析失败：{str(e)[:100]}',
                'error_code': 4002
            }, status=400)

        # 校验必要参数
        if record_id is None:
            logger.error("请求中缺少必要的 'id' 字段")
            return JsonResponse({
                'success': False,
                'message': "缺少必要参数 'id'",
                'error_code': 4003
            }, status=400)

        if not isinstance(record_id, int) or record_id <= 0:
            logger.error(f"参数 'id' 值不合法: {record_id}")
            return JsonResponse({
                'success': False,
                'message': "参数 'id' 必须为正整数",
                'error_code': 4004
            }, status=400)

        logger.info(f"请求删除记录ID: {record_id}")

        # 2. 构建并执行删除SQL
        try:
            # 使用参数化查询防止SQL注入
            # 注意：这里假设表名为 'ppg_record_index'，与实际表名一致
            delete_sql = "DELETE FROM ppg_record_index WHERE id = %s"
            query_params = (record_id,)

            logger.debug(f"执行SQL: {delete_sql}，参数: {query_params}")

            with connection.cursor() as cursor:
                cursor.execute(delete_sql, query_params)
                affected_rows = cursor.rowcount

            logger.info(f"删除操作影响行数: {affected_rows}")

            # 3. 根据影响行数返回响应
            if affected_rows > 0:
                logger.info(f"成功删除记录ID: {record_id}")
                return JsonResponse({
                    'success': True,
                    'message': '删除成功'
                }, status=200)
            else:
                logger.warning(f"未找到记录ID: {record_id}，可能已被删除或不存在")
                return JsonResponse({
                    'success': False,
                    'message': '记录不存在或删除失败'
                }, status=404)

        except Exception as db_error:
            logger.error(f"数据库操作失败: {str(db_error)}", exc_info=True)
            return JsonResponse({
                'success': False,
                'message': f'数据库操作失败：{str(db_error)[:200]}',
                'error_code': 5001
            }, status=500)

    except Exception as e:
        logger.error(f"接口处理过程发生未预期异常: {str(e)}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': f'服务器内部错误：{str(e)[:200]}',
            'error_code': 5000
        }, status=500)

"""用户一  界面接口函数部分 完"""

def delect_machineid_predict(request):
# 根据微信名称 删除数据 对应machineid 和 predict对应的数据
    if request.method == 'POST':
        print(request)
        weixinid = request.POST.get('weixinname')
        print("准备删除")
        print(weixinid)
        result =  yh.delect(weixinid)
        print(result)
        if result:
            return JsonResponse({'status': 'success', 'message': 'User data deleted.'})
        else:
            return JsonResponse({'status': 'error', 'message': 'User data not found.'}, status=404)
    else:
        return JsonResponse({'status': 'error', 'message': 'Invalid request method.'}, status=405)

def update_machineid(request):
    # 根据用户微信名称 修改他的machineid
    if request.method == 'POST':
        weixinid = request.POST.get('weixinname')
        machineid = request.POST.get('machineid')
        print("准备更新")
        print(weixinid)
        print(machineid)
        result = yh.update(weixinid, machineid)
        print(result)
        if result:
            return JsonResponse({'status': 'success', 'message': '数据更新'})
        else:
            return JsonResponse({'status': 'error', 'message': '不存在该数据'}, status=404)
    else:
        return JsonResponse({'status': 'error', 'message': 'Invalid request method.'}, status=405)

def guanli(request):
    return render(request,'guanli.html')

def guanli2(request):
    return render(request,'guanli2.html')

def guanli3(request):
    return render(request,'guanli3.html')

"""系统首页相关接口 开始"""
@csrf_exempt
@require_POST
def souye_cha(request):
    """
    首页统计查询接口 - 查询服务用户、温泉测试记录、服务时长
    数据来源: ppg_record_index表
    计算规则:
    1. 服务用户: 按name去重统计数量
    2. 温泉测试记录: 按id统计总条数
    3. 服务时长: 从remark字段提取min前数字(不超过15min，超过或NULL算0)，求和
    """
    try:
        logger.info("=== 开始处理首页统计查询请求 ===")

        # 初始化返回数据
        result_data = {
            'service_users': 0,
            'test_records': 0,
            'total_minutes': 0,
            'total_hours': "0h",
            'display_text': {
                'service_users': "0 服务用户",
                'test_records': "0 温泉监测记录",
                'total_hours': "0h 累计监测时长"
            }
        }

        try:
            # 1. 查询服务用户数（去重name）
            service_users_sql = """
            SELECT COUNT(DISTINCT name) as service_users 
            FROM ppg_record_index 
            WHERE name IS NOT NULL AND name != ''
            """

            # 2. 查询测试记录数
            test_records_sql = """
            SELECT COUNT(*) as test_records 
            FROM ppg_record_index
            """

            # 3. 查询所有remark用于计算时长
            remarks_sql = """
            SELECT remark 
            FROM ppg_record_index 
            WHERE remark IS NOT NULL AND remark != ''
            """

            with connection.cursor() as cursor:
                # 查询服务用户数
                try:
                    cursor.execute(service_users_sql)
                    row = cursor.fetchone()
                    if row and row[0] is not None:
                        result_data['service_users'] = int(row[0])
                except Exception as e:
                    logger.warning(f"查询服务用户数失败: {str(e)}")

                # 查询测试记录数
                try:
                    cursor.execute(test_records_sql)
                    row = cursor.fetchone()
                    if row and row[0] is not None:
                        result_data['test_records'] = int(row[0])
                except Exception as e:
                    logger.warning(f"查询测试记录数失败: {str(e)}")

                # 查询所有remark并计算总时长
                try:
                    cursor.execute(remarks_sql)
                    rows = cursor.fetchall()

                    total_minutes = 0
                    for row in rows:
                        remark = row[0]
                        if remark:
                            # 提取分钟数
                            minutes = extract_minutes_from_remark(str(remark))
                            if 1 <= minutes <= 15:
                                total_minutes += minutes

                    result_data['total_minutes'] = total_minutes
                except Exception as e:
                    logger.warning(f"查询remark失败: {str(e)}")

            # 计算小时显示格式
            total_hours = result_data['total_minutes'] / 60
            if total_hours.is_integer():
                total_hours_str = f"{int(total_hours)}h"
            else:
                total_hours_str = f"{total_hours:.1f}h"

            result_data['total_hours'] = total_hours_str
            result_data['display_text'] = {
                'service_users': f"{result_data['service_users']} 服务用户",
                'test_records': f"{result_data['test_records']} 温泉监测记录",
                'total_hours': f"{total_hours_str} 累计监测时长"
            }

            logger.info(f"查询结果: {result_data}")

            return JsonResponse({
                'success': True,
                'message': '查询成功',
                'data': result_data
            }, status=200)

        except Exception as db_error:
            logger.error(f"数据库查询错误: {str(db_error)}", exc_info=True)

            # 即使数据库出错，也返回默认值，保证前端能正常显示
            return JsonResponse({
                'success': True,
                'message': '查询成功（使用默认值）',
                'data': result_data
            }, status=200)

    except Exception as e:
        logger.error(f"接口异常: {str(e)}", exc_info=True)
        return JsonResponse({
            'success': False,
            'message': f'服务器内部错误：{str(e)[:200]}',
            'error_code': 5000
        }, status=500)


def extract_minutes_from_remark(remark):
    """
    从remark字段中提取分钟数
    支持格式: "15min", "15 min", "15分钟"
    超过15分钟或无效返回0
    """
    if not remark:
        return 0

    remark = str(remark).strip().lower()

    # 定义多种匹配模式
    patterns = [
        (r'^(\d+)\s*min\b', 1),  # "15min" 或 "15 min"
        (r'\b(\d+)\s*分钟\b', 1),  # "15分钟"
        (r'\b(\d+)\s*m\b', 1),  # "15m"
        (r'\b(\d+)\s*分钟\s*resting', 1),  # "15分钟 resting"
        (r'\b(\d+)\s*min\s*resting', 1),  # "15min resting"
    ]

    for pattern, group_index in patterns:
        match = re.search(pattern, remark)
        if match:
            try:
                minutes = int(match.group(group_index))
                # 检查分钟数是否在有效范围内
                if 1 <= minutes <= 15:
                    return minutes
                else:
                    return 0  # 超过15分钟或为0
            except (ValueError, IndexError):
                continue

    return 0

"""系统首页 完 """
