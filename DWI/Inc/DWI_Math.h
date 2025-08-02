namespace DWI
{
	const float PI = 3.1415926535897932f;

	class Archive;

	template< class T > inline T Abs(const T A)
	{
		return (A >= (T)0) ? A : -A; // use fabs() instead?
	}
	template< class T > inline T Max(const T A, const T B)
	{
		return (A >= B) ? A : B;
	}
	template< class T > inline T Min(const T A, const T B)
	{
		return (A <= B) ? A : B;
	}
	template< class T > inline T Clamp(const T X, const T Min, const T Max)
	{
		return X < Min ? Min : X < Max ? X : Max;
	}

	inline float Sqrt(float _X)
	{
		return sqrtf(_X);
	}

	inline float Round(float _X)
	{
		return floorf(_X + 0.5);
	}

	enum EAxis
	{
		X = 0,
		Y = 1,
		Z = 2,
	};

	class DWI_API Vector2
	{
	public:
		// Variables.
		float X, Y;

		// Constructors.
		Vector2()
		{}

		Vector2(float InX, float InY)
			: X(InX), Y(InY)
		{}

		explicit Vector2(float In)
			: X(In), Y(In)
		{}

		float* operator[](EAxis Axis)
		{
			return (float*)this + sizeof(float) * (char)Axis;
		}
		float* const operator[](EAxis Axis) const
		{
			return (float*)this + sizeof(float) * (char)Axis;
		}

		// Binary math operators.
		float operator^(const Vector2& V)
		{
			return V.Y * X - Y * V.X;
		}
		float operator|(const Vector2& V) const
		{
			return X * V.X + Y * V.Y;
		}
		friend Vector2 operator*(float Scale, const Vector2& V)
		{
			return Vector2(V.X * Scale, V.Y * Scale);
		}
		Vector2 operator+(const Vector2& V) const
		{
			return Vector2(X + V.X, Y + V.Y);
		}
		Vector2 operator-(const Vector2& V) const
		{
			return Vector2(X - V.X, Y - V.Y);
		}
		Vector2 operator*(double Scale) const
		{
			return Vector2(X * Scale, Y * Scale);
		}
		Vector2 operator/(double Scale) const
		{
			double RScale = 1.f / Scale;
			return Vector2(X * RScale, Y * RScale);
		}
		Vector2 operator*(const Vector2& V) const
		{
			return Vector2(X * V.X, Y * V.Y);
		}

		// Binary comparison operators.
		bool operator==(const Vector2& V) const
		{
			return X == V.X && Y == V.Y;
		}
		bool operator!=(const Vector2& V) const
		{
			return X != V.X || Y != V.Y;
		}

		// Unary operators.
		Vector2 operator-() const
		{
			return Vector2(-X, -Y);
		}

		// Assignment operators.
		Vector2& operator=(const Vector2& V)
		{
			X = V.X; Y = V.Y;
			return *this;
		}
		Vector2& operator+=(const Vector2& V)
		{
			X += V.X; Y += V.Y;
			return *this;
		}
		Vector2& operator-=(const Vector2& V)
		{
			X -= V.X; Y -= V.Y;
			return *this;
		}
		Vector2& operator*=(float Scale)
		{
			X *= Scale; Y *= Scale;
			return *this;
		}
		Vector2& operator/=(double V)
		{
			double RV = 1.f / V;
			X *= RV; Y *= RV;
			return *this;
		}
		Vector2& operator*=(const Vector2& V)
		{
			X *= V.X; Y *= V.Y;
			return *this;
		}
		Vector2& operator/=(const Vector2& V)
		{
			X /= V.X; Y /= V.Y;
			return *this;
		}

		// Simple functions.
		float Len() const
		{
			return Sqrt(X * X + Y * Y);
		}
		float LenSqr() const
		{
			return X * X + Y * Y;
		}
		float InvLen() const
		{
			return 1.0f / Len();
		}

		bool IsZero() const
		{
			return X == 0.f && Y == 0.f;
		}

		void Normalise()
		{
			float Scale = InvLen();
			X *= Scale; Y *= Scale;
		}
		void Normalise(float ExtraScale)
		{
			float Scale = InvLen() * ExtraScale;
			X *= Scale; Y *= Scale;
		}
		bool IsNormalised(float a2) const
		{
			float len = LenSqr();
			if (Abs(len - 1.0) > a2)
			{
				if (((int)len & 0x7FFFFFFF) != 0)
					return false;
			}
			return true;
		}
		bool IsValid() const
		{
			return _finite(LenSqr()) != 0;
		}

		friend Vector2 Min(const Vector2& A, const Vector2& B)
		{
			return Vector2(DWI::Min(A.X, B.X), DWI::Min(A.Y, B.Y));
		}
		friend Vector2 Max(const Vector2& A, const Vector2& B)
		{
			return Vector2(DWI::Max(A.X, B.X), DWI::Max(A.Y, B.Y));
		}
		friend void SetMin(Vector2& A, const Vector2& B)
		{
			A.X = DWI::Min(A.X, B.X);  A.Y = DWI::Min(A.Y, B.Y);
		}
		friend void SetMax(Vector2& A, const Vector2& B)
		{
			A.X = DWI::Max(A.X, B.X);  A.Y = DWI::Max(A.Y, B.Y);
		}

		static float MaxDenorm;
		static Vector2 Zero;
	};

	// todo: fix alignas(x)
#if BUILD_64 && 0
	class alignas(16) DWI_API Vector3
#else
	class DWI_API Vector3
#endif
	{
	public:
		// Variables.
		float X, Y, Z;

		// Constructors.
		Vector3()
		{}

		Vector3(float InX, float InY, float InZ)
			: X(InX), Y(InY), Z(InZ)
		{}

		Vector3(const Vector2& InVec, float InZ)
			: X(InVec.X), Y(InVec.Y), Z(InZ)
		{}

		explicit Vector3(float In)
			: X(In), Y(In), Z(In)
		{}

		float* operator[](EAxis Axis)
		{
			return (float*)this + sizeof(float) * (char)Axis;
		}
		float* const operator[](EAxis Axis) const
		{
			return (float*)this + sizeof(float) * (char)Axis;
		}

		// Binary math operators.
		Vector3 operator^(const Vector3& V) const
		{
			return Vector3
			(
				Y * V.Z - Z * V.Y,
				Z * V.X - X * V.Z,
				X * V.Y - Y * V.X
			);
		}
		float operator|(const Vector3& V) const
		{
			return X * V.X + Y * V.Y + Z * V.Z;
		}
		friend Vector3 operator*(float Scale, const Vector3& V)
		{
			return Vector3(V.X * Scale, V.Y * Scale, V.Z * Scale);
		}
		Vector3 operator+(const Vector3& V) const
		{
			return Vector3(X + V.X, Y + V.Y, Z + V.Z);
		}
		Vector3 operator-(const Vector3& V) const
		{
			return Vector3(X - V.X, Y - V.Y, Z - V.Z);
		}
		Vector3 operator*(double Scale) const
		{
			return Vector3(X * Scale, Y * Scale, Z * Scale);
		}
		Vector3 operator/(double Scale) const
		{
			double RScale = 1.f / Scale;
			return Vector3(X * RScale, Y * RScale, Z * RScale);
		}
		Vector3 operator*(const Vector3& V) const
		{
			return Vector3(X * V.X, Y * V.Y, Z * V.Z);
		}

		// Binary comparison operators.
		bool operator==(const Vector3& V) const
		{
			return X == V.X && Y == V.Y && Z == V.Z;
		}
		bool operator!=(const Vector3& V) const
		{
			return X != V.X || Y != V.Y || Z != V.Z;
		}

		// Unary operators.
		Vector3 operator-() const
		{
			return Vector3(-X, -Y, -Z);
		}

		// Assignment operators.
		Vector3& operator=(const Vector3& V)
		{
			X = V.X; Y = V.Y; Z = V.Z;
			return *this;
		}
		Vector3& operator+=(const Vector3& V)
		{
			X += V.X; Y += V.Y; Z += V.Z;
			return *this;
		}
		Vector3& operator-=(const Vector3& V)
		{
			X -= V.X; Y -= V.Y; Z -= V.Z;
			return *this;
		}
		Vector3& operator*=(double Scale)
		{
			X *= Scale; Y *= Scale; Z *= Scale;
			return *this;
		}
		Vector3& operator/=(double V)
		{
			double RV = 1.f / V;
			X *= RV; Y *= RV; Z *= RV;
			return *this;
		}
		Vector3& operator*=(const Vector3& V)
		{
			X *= V.X; Y *= V.Y; Z *= V.Z;
			return *this;
		}
		Vector3& operator/=(const Vector3& V)
		{
			X /= V.X; Y /= V.Y; Z /= V.Z;
			return *this;
		}

		// Simple functions.
		float Len() const
		{
			return Sqrt(X * X + Y * Y + Z * Z);
		}
		double LenSqr() const
		{
			return X * X + Y * Y + Z * Z;
		}

		float InvLen() const
		{
			return 1.0f / Len();
		}

		bool IsZero() const
		{
			return X == 0.f && Y == 0.f && Z == 0.f;
		}

		void Normalise()
		{
			float Scale = InvLen();
			X *= Scale; Y *= Scale; Z *= Scale;
		}
		void Normalise(float ExtraScale)
		{
			float Scale = InvLen() * ExtraScale;
			X *= Scale; Y *= Scale; Z *= Scale;
		}
		void FastNormalise()
		{
			Normalise();
		}
		Vector3 Project() const
		{
			float RZ = 1.f / Z;
			return Vector3(X * RZ, Y * RZ, 1);
		}
		bool IsNormalised(float a2) const
		{
			float len = LenSqr();
			if (Abs(len - 1.0) > a2)
			{
				if (((int)len & 0x7FFFFFFF) != 0)
					return false;
			}
			return true;
		}
		bool IsValid() const
		{
			return _finite(LenSqr()) != 0;
		}

		friend Vector3 Min(const Vector3& A, const Vector3& B)
		{
			return Vector3(Min(A.X, B.X), Min(A.Y, B.Y), Min(A.Z, B.Z));
		}
		friend Vector3 Max(const Vector3& A, const Vector3& B)
		{
			return Vector3(Max(A.X, B.X), Max(A.Y, B.Y), Max(A.Z, B.Z));
		}
		friend void SetMin(Vector3& A, const Vector3& B)
		{
			A.X = Min(A.X, B.X);  A.Y = Min(A.Y, B.Y);  A.Z = Min(A.Z, B.Z);
		}
		friend void SetMax(Vector3& A, const Vector3& B)
		{
			A.X = Max(A.X, B.X);  A.Y = Max(A.Y, B.Y);  A.Z = Max(A.Z, B.Z);
		}

		void operator>>(Archive& Ar);

		static float MaxDenorm;
		static Vector3 Zero;
	};

	class DWI_API Vector4
	{
	public:
		float X;
		float Y;
		float Z;
		float W;

		Vector4(float InX, float InY, float InZ, float InW)
			: X(InX), Y(InY), Z(InZ), W(InW)
		{}

		static float MaxDenorm;
		static Vector4 Zero;
	};

	class DWI_API Dir2 : public Vector2
	{
	};

	class DWI_API Dir3 : public Vector3
	{
	public:
		Dir3()
		{}

		Dir3(float InX, float InY, float InZ, bool bDontNormalise)
			: Vector3(InX, InY, InZ)
		{
			if( !bDontNormalise )
				Normalise();
		}

		Dir3(const Vector3& InVec, bool bDontNormalise)
			: Vector3(InVec)
		{
			if( !bDontNormalise )
				Normalise();
		}

		// Assignment operators.
		Dir3& operator=(const Vector3& V)
		{
			X = V.X; Y = V.Y; Z = V.Z;
			Normalise();
			return *this;
		}

		static Dir3 Axes[];
		static Dir3 XAxis;
		static Dir3 YAxis;
		static Dir3 ZAxis;
	};

	class DWI_API Plane : public Vector4
	{
	};

	class DWI_API Matrix3
	{
	public:
		Vector3 Row0;
		Vector3 Row1;
		Vector3 Row2;

		struct OpInv
		{
			const Matrix3& M1;

			OpInv(const Matrix3& M1) : M1(M1)
			{
			}
		};

		struct OpTrans
		{
			const Matrix3& M1;

			OpTrans(const Matrix3& M1) : M1(M1)
			{
			}
		};

		struct OpConcat
		{
			const Matrix3& M1;
			const Matrix3& M2;

			OpConcat(const Matrix3& M1, const Matrix3& M2) : M1(M1), M2(M2)
			{
			}
		};

		struct OpConcatInv
		{
			const Matrix3& M1;
			const Matrix3& M2;

			OpConcatInv(const Matrix3& M1, const Matrix3& M2) : M1(M1), M2(M2)
			{
			}
		};

		Matrix3()
		{
			Row0 = Vector3(1.0, 0.0, 0.0);
			Row1 = Vector3(0.0, 1.0, 0.0);
			Row2 = Vector3(0.0, 0.0, 1.0);
		}

		explicit Matrix3(float Scale)
		{
			Row0 = Vector3(Scale, 0.0, 0.0);
			Row1 = Vector3(0.0, Scale, 0.0);
			Row2 = Vector3(0.0, 0.0, Scale);
		}

		Matrix3(OpInv& Matrix)
		{
			*this = Matrix;
		}

		Matrix3(OpTrans& Matrix)
		{
			*this = Matrix;
		}

		Matrix3(OpConcat& Matrix)
		{
			*this = Matrix;
		}

		Matrix3(OpConcatInv& Matrix)
		{
			*this = Matrix;
		}

		Matrix3& operator=(OpInv Matrix)
		{
			const Matrix3& M1 = Matrix.M1;

			float InvDet = 1.0f / (	(M1.Row0.Y * M1.Row1.Z - M1.Row1.Y * M1.Row0.Z) * M1.Row2.X +
									(M1.Row1.X * M1.Row0.Z - M1.Row0.X * M1.Row1.Z) * M1.Row2.Y +
									(M1.Row1.Y * M1.Row0.X - M1.Row1.X * M1.Row0.Y) * M1.Row2.Z);

			Row0.X = (M1.Row1.Y * M1.Row2.Z - M1.Row2.Y * M1.Row1.Z) * InvDet;
			Row0.Y = (M1.Row2.Y * M1.Row0.Z - M1.Row2.Z * M1.Row0.Y) * InvDet;
			Row0.Z = (M1.Row0.Y * M1.Row1.Z - M1.Row1.Y * M1.Row0.Z) * InvDet;

			Row1.X = (M1.Row2.X * M1.Row1.Z - M1.Row1.X * M1.Row2.Z) * InvDet;
			Row1.Y = (M1.Row2.Z * M1.Row0.X - M1.Row2.X * M1.Row0.Z) * InvDet;
			Row1.Z = (M1.Row1.X * M1.Row0.Z - M1.Row0.X * M1.Row1.Z) * InvDet;

			Row2.X = (M1.Row1.X * M1.Row2.Y - M1.Row1.Y * M1.Row2.X) * InvDet;
			Row2.Y = (M1.Row0.Y * M1.Row2.X - M1.Row2.Y * M1.Row0.X) * InvDet;
			Row2.Z = (M1.Row1.Y * M1.Row0.X - M1.Row1.X * M1.Row0.Y) * InvDet;

			return *this;
		}

		Matrix3& operator=(OpTrans Matrix)
		{
			const Matrix3& M1 = Matrix.M1;

			Row0.X = M1.Row0.X;
			Row0.Y = M1.Row1.X;
			Row0.Z = M1.Row2.X;

			Row1.X = M1.Row0.Y;
			Row1.Y = M1.Row1.Y;
			Row1.Z = M1.Row2.Y;

			Row2.X = M1.Row0.Z;
			Row2.Y = M1.Row1.Z;
			Row2.Z = M1.Row2.Z;

			return *this;
		}

		Matrix3& operator=(OpConcat Matrix)
		{
			const Matrix3& M1 = Matrix.M1;
			const Matrix3& M2 = Matrix.M2;

			// Perform matrix multiplication
			Row0.X = M1.Row0.Z * M2.Row2.X + M1.Row0.Y * M2.Row1.X + M1.Row0.X * M2.Row0.X;
			Row0.Y = M1.Row0.Z * M2.Row2.Y + M1.Row0.X * M2.Row0.Y + M1.Row0.Y * M2.Row1.Y;
			Row0.Z = M1.Row0.Z * M2.Row2.Z + M1.Row0.X * M2.Row0.Z + M1.Row0.Y * M2.Row1.Z;

			Row1.X = M1.Row1.Y * M2.Row1.X + M1.Row1.Z * M2.Row2.X + M1.Row1.X * M2.Row0.X;
			Row1.Y = M1.Row1.Y * M2.Row1.Y + M1.Row1.Z * M2.Row2.Y + M1.Row1.X * M2.Row0.Y;
			Row1.Z = M1.Row1.Y * M2.Row1.Z + M1.Row1.Z * M2.Row2.Z + M2.Row0.Z * M1.Row1.X;

			Row2.X = M1.Row2.Y * M2.Row1.X + M1.Row2.Z * M2.Row2.X + M2.Row0.X * M1.Row2.X;
			Row2.Y = M1.Row2.Y * M2.Row1.Y + M1.Row2.Z * M2.Row2.Y + M1.Row2.X * M2.Row0.Y;
			Row2.Z = M1.Row2.Y * M2.Row1.Z + M1.Row2.Z * M2.Row2.Z + M2.Row0.Z * M1.Row2.X;

			return *this;
		}

		Matrix3& operator=(OpConcatInv Matrix)
		{
			OpInv InvM1 = OpInv(Matrix.M1);

			const Matrix3& M1 = InvM1;
			const Matrix3& M2 = Matrix.M2;

			*this = OpConcat(M1, M2);

			return *this;
		}

		OpInv operator~() const
		{
			return OpInv(*this);
		}

	protected:
		Vector3 InvMat(const Vector3& Vec) const
		{
			// Compute the determinant and cofactor-based inverse
			float InvDet = 1.0f / (	(Row0.Y * Row1.Z - Row1.Y * Row0.Z) * Row2.X +
									(Row1.X * Row0.Z - Row0.X * Row1.Z) * Row2.Y +
									(Row1.Y * Row0.X - Row1.X * Row0.Y) * Row2.Z);

			// Compute the inverse transformation (apply adjugate matrix to the vector)
			Vector3 Result;

			Result.X = ((Row1.Y * Row2.Z - Row2.Y * Row1.Z) * Vec.X +
						(Row2.X * Row1.Z - Row1.X * Row2.Z) * Vec.Y +
						(Row1.X * Row2.Y - Row1.Y * Row2.X) * Vec.Z) * InvDet;

			Result.Y = ((Row2.Y * Row0.Z - Row2.Z * Row0.Y) * Vec.X +
						(Row2.Z * Row0.X - Row2.X * Row0.Z) * Vec.Y +
						(Row0.Y * Row2.X - Row2.Y * Row0.X) * Vec.Z) * InvDet;

			Result.Z = ((Row0.Y * Row1.Z - Row1.Y * Row0.Z) * Vec.X +
						(Row1.X * Row0.Z - Row0.X * Row1.Z) * Vec.Y +
						(Row1.Y * Row0.X - Row1.X * Row0.Y) * Vec.Z) * InvDet;

			return Result;
		}
	};

	class DWI_API VRotate3
	{
	public:
		float X, Y, Z;

		VRotate3() : X(0.0), Y(0.0), Z(0.0)
		{}
		VRotate3(float InX, float InY, float InZ) : X(InX), Y(InY), Z(InZ)
		{}
		VRotate3(const Vector3& InVec) : X(InVec.X), Y(InVec.Y), Z(InVec.Z)
		{}

		Vector3 Vector() const
		{
			return Vector3(X, Y, Z);
		}

		float Len() const
		{
			return Sqrt(X * X + Y * Y + Z * Z);
		}
		double LenSqr() const
		{
			return X * X + Y * Y + Z * Z;
		}

		float InvLen() const
		{
			return 1.0f / Len();
		}

		bool IsZero() const
		{
			return X == 0.f && Y == 0.f && Z == 0.f;
		}

		void Normalise()
		{
			float Scale = InvLen();
			X *= Scale; Y *= Scale; Z *= Scale;
		}

		void operator>>(Archive& Ar);
	};

	class DWI_API Rotate3 : public DWI::VRotate3
	{
	public:
		float W;

		Rotate3()
		:	VRotate3(), W(1.0)
		{}
		Rotate3(float InW, const Vector3& InVec, bool bNormalise = false)
		:	VRotate3(InVec), W(InW)
		{
			if (bNormalise)
			{
				Normalise(false);
			}
		}
		Rotate3(float InW, float InX, float InY, float InZ, bool bNormalise = false)
		:	VRotate3(InX, InY, InZ), W(InW)
		{
			if (bNormalise)
			{
				Normalise(false);
			}
		}
		Rotate3(const VRotate3& VRot)
		{
			X = VRot.X;
			Y = VRot.Y;
			Z = VRot.Z;

			W = Sqrt(Max(1.0f - (float)VRot.LenSqr(), 0.0f));
			if( W == 1.0 && !IsZero() )
				W = MaxCosine;
		}
		Rotate3(const Vector3& Vec)
		{
			X = 0.0;
			Y = 0.0;
			Z = 0.0;

			float Len = Vec.Len();
			if( Len == 0.0 )
				*this = Rotate3::Identity;
			else
			{
				W = cos(Len / 2.0);

				float NormSine = sin(Len / 2.0) / Len;
				VRotate3::operator=( Vec * NormSine );
			}
		}
		Rotate3(const Dir3& Dir, float Len)
		{
			if( Len == 0.0 )
				*this = Rotate3::Identity;
			else
			{
				W = cos(Len / 2.0);

				float NormSine = sin(Len / 2.0);
				VRotate3::operator=( Dir * NormSine );
			}
		}
		Rotate3(const Dir3& From, const Dir3& To)
		{
			// todo: implement;
			*this = Rotate3::Identity;
		}
		Rotate3(const Dir3& From, const Dir3& To, const Dir3& Axis)
		{
			X = 0.0;
			Y = 0.0;
			Z = 0.0;

			float DotFrom = Axis | From;
			float DotTo = Axis | To;

			bool bRotate;
			float Dot;
			if( fabs(DotTo) + fabs(DotFrom) <= 0.00001 )
			{
				bRotate = false;

				Dot = To | From;
			}
			else
			{
				bRotate = true;

				Dir3 OrthFrom(From.X - (Axis.X * DotFrom), From.Y - (Axis.Y * DotFrom), From.Z - (Axis.Z * DotFrom), false);
				Dir3 OrthTo(To.X - (Axis.X * DotTo), To.Y - (Axis.Y * DotTo), To.Z - (Axis.Z * DotTo), false);
				Dot = OrthTo | OrthFrom;
			}

			float HalfDot = (Dot + 1.0) * 0.5;
			float HalfDotSqrt = Sqrt(HalfDot);

			W = HalfDotSqrt;
			if( (To.Z * From.Y - To.Y * From.Z) * Axis.X +
				(To.X * From.Z - To.Z * From.X) * Axis.Y +
				(To.Y * From.X - To.X * From.Y) * Axis.Z < 0.0 )
				W = -HalfDotSqrt;

			VRotate3::operator=( Axis * Sqrt(1.0 - HalfDot) );

			if( bRotate )
			{
				Dir3 NewFrom = Dir3(Rotate(From), true);
				*this *= Rotate3(NewFrom, To);
			}
		}

		void Normalise(bool bForce)
		{
			float Len = LenSqr();
			if ( bForce || Abs(Len - 1.0) > Rotate3::MaxDenorm )
			{
				//
				// The approximate inverse square root of a number L near 1 is:
				// 
				//	L^(-.5) ~= 1 -.5 (L-1) = 1.5 - .5 L
				// 
				float Scale = 1.5f - Len * 0.5f;
				W *= Scale;
				X *= Scale;
				Y *= Scale;
				Z *= Scale;
			}
		}

		Rotate3 Multiply(float Scale, float RotationOffset) const
		{
			float Length = Len();
			Length = Clamp(Length, -1.0f, 1.0f);

			if (Length == 0.0f)
				return *this;

			// Compute the scaled angle of rotation
			float Angle = (asin(Length) + PI * RotationOffset) * Scale;

			// Normalize and apply scaling to the axis part
			float AxisScale = sin(Angle) / Length;

			float Sign = (W >= 0.0f) ? 1.0f : -1.0f;
			return Rotate3(cos(Angle) * Sign, X * AxisScale, Y * AxisScale, Z * AxisScale, true);
		}

		Matrix3 GetMatrix3() const
		{
			Matrix3 Matrix;

			float xx = X * X;
			float yy = Y * Y;
			float zz = Z * Z;
			float ww = W * W;

			float xy = X * Y;
			float xz = X * Z;
			float yz = Y * Z;

			float wx = W * X;
			float wy = W * Y;
			float wz = W * Z;

			Matrix.Row0.X = (ww + xx - 0.5f) * 2.0f;
			Matrix.Row0.Y = (xy + wz) * 2.0f;
			Matrix.Row0.Z = (xz - wy) * 2.0f;

			Matrix.Row1.X = (xy - wz) * 2.0f;
			Matrix.Row1.Y = (ww + yy - 0.5f) * 2.0f;
			Matrix.Row1.Z = (wx + yz) * 2.0f;

			Matrix.Row2.X = (wy + xz) * 2.0f;
			Matrix.Row2.Y = (yz - wx) * 2.0f;
			Matrix.Row2.Z = (ww + zz - 0.5f) * 2.0f;

			return Matrix;
		}

	protected:
		float LenSqr() const
		{
			return X * X + Y * Y + Z * Z + W * W;
		}

		Rotate3 Rotate(const Rotate3& Other) const
		{
			Rotate3 result;

			result.X = Other.W * X + Other.X * W - Other.Y * Z + Other.Z * Y;
			result.Y = Other.W * Y + Other.Y * W - Other.Z * X + Other.X * Z;
			result.Z = Other.W * Z + Other.Z * W - Other.X * Y + Other.Y * X;
			result.W = Other.W * W - Other.X * X - Other.Z * Z - Other.Y * Y;

			result.Normalise(false);

			return result;
		}

		Vector3 Rotate(const Vector3& Vec) const
		{
			Vector3 result;

			// Precompute terms based on the quaternion components
			float wSquaredMinusHalf = W * W - 0.5;
			float xy = X * Y;
			float xz = X * Z;
			float yz = Y * Z;
			float wx = W * X;
			float wy = W * Y;
			float wz = W * Z;

			// Calculate the rotated vector components
			float rotatedX = (X * X + wSquaredMinusHalf) * Vec.X + (xy - wz) * Vec.Y + (xz + wy) * Vec.Z;
			float rotatedY = (xy + wz) * Vec.X + (Y * Y + wSquaredMinusHalf) * Vec.Y + (yz - wx) * Vec.Z;
			float rotatedZ = (xz - wy) * Vec.X + (yz + wx) * Vec.Y + (Z * Z + wSquaredMinusHalf) * Vec.Z;

			// Store the final Result (rotated vector)
			result.X = 2 * rotatedX;
			result.Y = 2 * rotatedY;
			result.Z = 2 * rotatedZ;

			return result;
		}

		Rotate3 UnRotate(const Rotate3& Other) const
		{
			Rotate3 result;

			result.X = Other.X * W - Other.W * X + Other.Y * Z - Other.Z * Y;
			result.Y = Other.Y * W - Other.W * Y + Other.Z * X - Other.X * Z;
			result.Z = Other.Z * W - Other.W * Z + Other.X * Y - Other.Y * X;
			result.W = Other.X * X + Other.Z * Z + Other.Y * Y + Other.W * W;

			result.Normalise(false);

			return result;
		}

		static const float MaxDenorm;
		static const float MaxCosine;

	public:
		Rotate3 operator*(const Rotate3& Other) const
		{
			return Other.Rotate(*this);
		}

		Rotate3& operator*=(const Rotate3& Other)
		{
			*this = *this * Other;
			return *this;
		}

		Rotate3 operator/(const Rotate3& Other) const
		{
			return Other.UnRotate(*this);
		}

		Rotate3& operator/=(const Rotate3& Other)
		{
			*this = *this / Other;
			return *this;
		}

		Rotate3 operator*(float Scale) const
		{
			return Multiply(Scale, 0.0);
		}

		Rotate3& operator*=(float Scale)
		{
			*this = *this * Scale;
			return *this;
		}

		Rotate3 operator~() const
		{
			return Rotate3(W, -X, -Y, -Z);
		}

		double operator|(const Rotate3& Other) const
		{
			return Abs(X * Other.X + Y * Other.Y + Z * Other.Z + W * Other.W);
		}

		bool operator==(const Rotate3& Other) const
		{
			return (*this | Other) == 1.0;
		}

		friend Vector3 operator*(const Vector3& Vec, const Rotate3& Rot)
		{
			return Rot.Rotate(Vec);
		}

		static float MagToAngle(float Mag)
		{
			return asin(Sqrt(Clamp(Mag, 0.0f, 1.0f))) * 2.0;
		}

		static float DiffAngle(const Rotate3& A, const Rotate3& B)
		{
			double Result = A | B;
			return MagToAngle(1.0 - Result * Result);
		}

		void operator>>(Archive& Ar);

		static const Rotate3 Identity;

		friend class Placement3;
	};

	Rotate3 Interp(const Rotate3& A, const Rotate3& B, float Alpha);

	class DWI_API Transform3
	{
	public:
		Matrix3 Matrix;
		Vector3 Origin;

		Transform3()
		{
		}

		Transform3(const Matrix3& _Matrix, const Vector3& _Origin) : Matrix(_Matrix), Origin(_Origin)
		{
		}

		Transform3(const Vector3& _Origin) : Origin(_Origin)
		{
		}

		Transform3 operator~() const
		{
			Transform3 InvTransform;
			InvTransform.Matrix = ~Matrix;

			// Transform3::SetOrigin?
            InvTransform.Origin.X = -Origin.Z * InvTransform.Matrix.Row2.X + -Origin.Y * InvTransform.Matrix.Row1.X + -Origin.X * InvTransform.Matrix.Row0.X;
            InvTransform.Origin.Y = -Origin.Z * InvTransform.Matrix.Row2.Y + -Origin.X * InvTransform.Matrix.Row0.Y + -Origin.Y * InvTransform.Matrix.Row1.Y;
            InvTransform.Origin.Z = -Origin.Z * InvTransform.Matrix.Row2.Z + -Origin.X * InvTransform.Matrix.Row0.Z + -Origin.Y * InvTransform.Matrix.Row1.Z;

            return InvTransform;
		}
	};

	class DWI_API Placement3
	{
	public:
		Rotate3 Quat;
		Vector3 Pos;

		Placement3( const Rotate3& InQ, const Vector3& InP )
			:	Quat(InQ), Pos(InP)
		{}
		Placement3( const Rotate3& InQ )
			:	Quat(InQ), Pos(Vector3::Zero)
		{}
		Placement3( const Vector3& InP )
			:	Quat(Rotate3::Identity), Pos(InP)
		{}
		Placement3()
			:	Quat(Rotate3::Identity), Pos(Vector3::Zero)
		{}

		Placement3& operator*=(const Placement3& Other)
		{
			Quat *= Other.Quat;
			Pos = Other.Quat.Rotate(Pos) + Other.Pos;

			return *this;
		}

		Placement3& operator*=(const Rotate3& OtherQuat)
		{
			Quat *= OtherQuat;
			Pos = OtherQuat.Rotate(Pos);

			return *this;
		}

		Placement3 operator~() const
		{
			Placement3 Result = Placement3(~Quat, -Pos);

			Result.Pos = Result.Quat.Rotate(Result.Pos);

			return Result;
		}

		bool operator==(const Placement3& Other) const
		{
			return Quat == Other.Quat && Pos == Other.Pos;
		}

		Placement3& operator/=(const Placement3& Other)
		{
			Quat /= Other.Quat;
			Pos = (~Other.Quat).Rotate(Pos - Other.Pos);

			return *this;
		}

		Placement3& operator/=(const Rotate3& OtherRot)
		{
			Quat /= OtherRot;
			Pos = (~OtherRot).Rotate(Pos);

			return *this;
		}

		operator Transform3() const
		{
			return Transform3(Quat.GetMatrix3(), Pos);
		}

#if !CPP_98 && UNDYING_COMPAT
		Placement3& operator=(const Placement3&) = default;
#endif

		void operator>>(Archive& Ar);

		static const Placement3 Identity;
	};

	class DWI_API Box
	{
	public:
		Vector3 Min;
		Vector3 Max;

		Box() : Min(3.4028235e38f), Max(-3.4028235e38f)
		{
		}

		Box(const Vector3& InExt) : Min(InExt), Max(InExt)
		{
		}

		Box(const Vector3& InMin, const Vector3& InMax) : Min(InMin), Max(InMax)
		{
		}

		bool Initialised() const
		{
			return Min.X <= Max.X;
		}

		void Add(const Vector3& Other)
		{
			Min.X = DWI::Min( Min.X, Other.X );
			Min.Y = DWI::Min( Min.Y, Other.Y );
			Min.Z = DWI::Min( Min.Z, Other.Z );

			Max.X = DWI::Max( Max.X, Other.X );
			Max.Y = DWI::Max( Max.Y, Other.Y );
			Max.Z = DWI::Max( Max.Z, Other.Z );
		}

		void Add(const Box& Other)
		{
			Min.X = DWI::Min( Min.X, Other.Min.X );
			Min.Y = DWI::Min( Min.Y, Other.Min.Y );
			Min.Z = DWI::Min( Min.Z, Other.Min.Z );

			Max.X = DWI::Max( Max.X, Other.Max.X );
			Max.Y = DWI::Max( Max.Y, Other.Max.Y );
			Max.Z = DWI::Max( Max.Z, Other.Max.Z );
		}

		bool Contains(const Vector3& Other)
		{
			return	Other.X >= Min.X && Other.X <= Max.X &&
					Other.Y >= Min.Y && Other.Y <= Max.Y &&
					Other.Z >= Min.Z && Other.Z <= Max.Z;
		}

		void operator*=(float Scale)
		{
			Min *= Scale;
			Max *= Scale;
		}
	};

	class DWI_API Presence3
	{
	public:
		Placement3 Place;
		float Unknown;
	};

	class DWI_API Cylinder
	{
	public:
		float Bottom;
		float Top;
		float Radius;
		Dir3 Dir;

		Cylinder()
		{
			Bottom = 0.0;
			Top = 0.0;
			Radius = 0.0;
			Dir = Dir3::ZAxis;
		}

		Cylinder(float Bottom, float Top, float Radius, const Dir3& Dir = Dir3::ZAxis) : Bottom(Bottom), Top(Top), Radius(Radius), Dir(Dir)  
		{
		}

		void Add(const Vector3& Vec)
		{
			float Dot = Dir.X * Vec.X + Dir.Y * Vec.Y + Dir.Z * Vec.Z;
			if( Dot < Bottom )
				Bottom = Dot;
			if( Dot > Top )
				Top = Dot;

            double PerpendicularDistanceSquared = Vec.LenSqr() - Dot * Dot;
            if( PerpendicularDistanceSquared > Radius * Radius )
                Radius = Sqrt(PerpendicularDistanceSquared);
		}

#if !CPP_98 && UNDYING_COMPAT
		Cylinder& operator=(const Cylinder&) = default;
#endif

		void operator>>(Archive& Ar);
	};
}
