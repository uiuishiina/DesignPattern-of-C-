#pragma once

/*
//
	=== イテレーターパターン ===

	iterator (反復子) のことであり、要素の集まりを保有するObjの各要素に順にアクセスするための方法を提供するパターン

	特定の要素を持つ (Obj) を保有する (コンテナ) を走査したい場合に、のちの [拡張性] と [独立性] を保証できるデザインパターン
	STLのコンテナは基本的にこのイテレーターパターンを採用しており、どのようなコンテナであっても類似性の高いアクセスができるようになっている

	具体的な運用場面として、特定の構造体やクラスを [継承] し、 [多態性] を持たせる設計の場合に効果を発揮すると考えられる。

	例)
		//=============================================
		//継承する基底構造体
		struct Base_student {
			int age_{};
			string name_{};
		}

		//---------------------------------------------

		//構造体を保存する自作コンテナ
		class students_ {

			//保存する配列
			Base_student[] student_array{};

			//保存されている数
			int student_size{};

		public:
			
			//初期化コンストラクタ
			students_() = delete;
			students_(int size) {
				student_array = new Base_student[size];
			};

			//デストラクタ
			~students_() {
				delete student_array;
			}

			//送られたデータを保存して、数を更新
			void add_student(Base_student student) {
				student_array[student_size++] = student;
			}

			//保存されたデータにアクセスする関数
			Base_student get_student(int index)const noexcept {
				return student_array[index];
			}

			//保存された数を取得する関数
			int get_size()const noexcept {
				return student_size;
			}
		};
		//---------------------------------------------
		//=============================================

		上記のコンテナを順に出力したいとき、アクセスするためには [配列データの内容] と [配列サイズ] を知る必要がある
		
		//=============================================

		例) 
		{
			//コンテナクラス作成
			students_ list(10);

			//
				...データ保存
			//

			//サイズ取得
			auto size = list.get_size();

			//アクセス
			for(int i = 0; i < size; i++) {
				cout << list.get_student(i).name_ << endl;
			}
		}

		//=============================================

		しかし派生構造体を増やすにつれ、利用側がその都度対応を変えないと置けない場合がある。 (例1) 
		さらには、 [データ構造] が [配列] ではなく [木構造] などになるとデータのアクセス方法すら変わる。 (例2) 

		//=============================================

		例1)
		//性別列挙体 ...決して配慮したわけではない
		enum class gender {
			man, woman
		}

		//継承した派生構造体
		struct derivative_student : public Base_student {
			int age_{};
			string name_{};
			gender gender_{};
		}
		//=============================================

		//=============================================

		例2)
		{
			//コンテナクラス作成
			students_ list(10);

			//
				...データ保存
			//

			//サイズ取得
			auto size = list.get_size();

			//アクセス例
			{
			void A(list.get_student value) {
				cout << value.name_() << endl;

				//自作コンテナクラスで子供がいるか判定する
				for (const auto& child : value->getChildren()) {
					A(child);
				}
			}
				
			}
		}
		//=============================================

		このように極少数であれば問題ないが数が増す程比例して、 [利用する側の実装量] が増えて行ってしまう。
		これを解決するのが [イテレーターパターン] である。

		//=============================================

		例)

		//イテレーター基底クラス

		template<typename T>
		class IteraterBase {
			public:

			//コンストラクタ
			 virtual ~Iterator() = default;

			//次の要素があるか
			virtual bool hasNext() const = 0;

			//次の要素を返す
			virtual T next() = 0;
		}
		//=============================================

		これを継承して、構造を利用側が気にすることなくアクセスできるように設計する

		//=============================================

		template<typename T>
		class ListIterator : public IteraterBase<T> {
			const std::vector<T>& data;
			size_t index = 0;

		public:
			ListIterator(const std::vector<T>& v) : data(v) {}

			bool has_next() const override {
				return index < data.size();
			}

			T next() override {
				return data[index++];
			}
		};
//
*/